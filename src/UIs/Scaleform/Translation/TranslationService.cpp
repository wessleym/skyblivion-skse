#include "TranslationService.h"
#include "TranslationContract.h"
#include "Papyrus/ModEvents.h"

#include <Windows.h>

#include <algorithm>
#include <fstream>
#include <optional>
#include <string_view>

namespace Translation {

	namespace {
		std::string ToLowerAscii(std::string text) {
			std::transform(text.begin(), text.end(), text.begin(),
				[](unsigned char c) { return static_cast<char>(std::tolower(c)); });
			return text;
		}

		std::string CurrentLanguage() {
			if (auto* setting = RE::GetINISetting("sLanguage:General")) {
				if (setting->GetType() == RE::Setting::Type::kString) {
					if (const char* value = setting->GetString(); value && *value) {
						return ToLowerAscii(value);
					}
				}
			}
			return TranslationContract::FallbackLanguage;
		}

		//The translation map is keyed by wide strings. The files are UTF-8 so they diff and merge like source.
		std::string Narrow(std::wstring_view wide) {
			if (wide.empty()) {
				return {};
			}
			const int needed = ::WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
			if (needed <= 0) {
				return {};
			}
			std::string utf8(static_cast<std::size_t>(needed), '\0');
			::WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), utf8.data(), needed, nullptr, nullptr);
			return utf8;
		}

		std::wstring Widen(std::string_view utf8) {
			if (utf8.empty()) {
				return {};
			}
			const int needed = ::MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
			if (needed <= 0) {
				return {};
			}
			std::wstring wide(static_cast<std::size_t>(needed), L'\0');
			::MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), wide.data(), needed);
			return wide;
		}

		//Interns text the way the game's translator does, with its case kept.
		//RE::BSFixedStringW's constructor looks text up without regard to case and hands back the first spelling the
		//game interned. A key made that way lands on the game's "$MAGIC" when the file says "$Magic", and Translate,
		//which keys case-sensitively, then never finds it; a value comes out in the casing of an earlier value.
		//GetCachedString is the function Translate keys with. It assigns into a fixed string's single pointer.
		RE::BSFixedStringW InternExact(std::wstring& text) {
			static_assert(sizeof(RE::BSFixedStringW) == sizeof(wchar_t*));
			RE::BSFixedStringW interned;
			RE::BSScaleformTranslator::GetCachedString(reinterpret_cast<wchar_t**>(std::addressof(interned)), text.data(), 0);
			return interned;
		}

		std::optional<std::filesystem::path> ResolveFolder(const std::string& language) {
			std::error_code error;
			const std::filesystem::path root{ TranslationContract::StringsRoot };
			if (auto preferred = root / language; std::filesystem::is_directory(preferred, error)) {
				return preferred;
			}
			if (auto fallback = root / TranslationContract::FallbackLanguage; std::filesystem::is_directory(fallback, error)) {
				Log::WARN("TranslationService: No '{}' folder. Falling back to '{}'.", language, TranslationContract::FallbackLanguage);
				return fallback;
			}
			return std::nullopt;
		}

		void StripUtf8Bom(std::string& line) {
			if (line.size() >= 3 && static_cast<unsigned char>(line[0]) == 0xEF &&
				static_cast<unsigned char>(line[1]) == 0xBB && static_cast<unsigned char>(line[2]) == 0xBF) {
				line.erase(0, 3);
			}
		}
	}

	void TranslationService::Register() {
		if (!Papyrus::ModEvents::AddSink(&s_sink)) {
			Log::WARN("TranslationService: No mod-event source. {} will not be heard.", TranslationContract::ModEvent::ReloadStrings);
		}
		Reload();
	}

	int TranslationService::LoadFile(const std::filesystem::path& path) {
		std::ifstream file(path, std::ios::binary);
		const auto fileName = path.filename().string();
		if (!file) {
			Log::ERROR("TranslationService: Cannot open {}.", fileName);
			return -1;
		}

		int parsed = 0;
		int lineNumber = 0;
		std::string line;
		while (std::getline(file, line)) {
			++lineNumber;
			if (lineNumber == 1) {
				StripUtf8Bom(line);
			}
			if (!line.empty() && line.back() == '\r') {
				line.pop_back();
			}

			std::string key;
			std::string value;
			switch (StringsFormat::Parse(line, key, value)) {
			case StringsFormat::Line::kSkip:
				continue;
			case StringsFormat::Line::kNoSeparator:
				Log::WARN("TranslationService: {}({}) has no separator. Skipped.", fileName, lineNumber);
				continue;
			case StringsFormat::Line::kEmptyKey:
				Log::WARN("TranslationService: {}({}) has an empty key. Skipped.", fileName, lineNumber);
				continue;
			case StringsFormat::Line::kEntry:
				break;
			}

			auto wideKey = Widen(key);
			auto wideValue = Widen(StringsFormat::ExpandEscapes(value));
			if (wideKey.empty()) {
				Log::WARN("TranslationService: {}({}) has a key that failed to convert. Skipped.", fileName, lineNumber);
				continue;
			}

			auto [staged, inserted] = s_staged.try_emplace(key);
			if (!inserted) {
				//Not an error, since the later file wins, but logged because cross-file key collisions are otherwise silent.
				Log::WARN("TranslationService: Key {} redefined in {} (was {}).", key, fileName, staged->second.file);
			}
			staged->second = { fileName, std::move(wideKey), std::move(wideValue) };
			++parsed;
		}

		Log::INFO("TranslationService: {} -> {} entries.", fileName, parsed);
		return parsed;
	}

	std::optional<std::string> TranslationService::Text(const std::string& key) {
		const auto staged = s_staged.find(key);
		if (staged == s_staged.end()) {
			return std::nullopt;
		}
		return Narrow(staged->second.value);
	}

	int TranslationService::Apply() {
		auto* manager = RE::BSScaleformManager::GetSingleton();
		auto* translator = manager && manager->loader
			? manager->loader->GetStateAddRef<RE::BSScaleformTranslator>(RE::GFxState::StateType::kTranslator)
			: nullptr;
		if (!translator) {
			Log::ERROR("TranslationService: Scaleform translator unavailable. Nothing applied.");
			return -1;
		}

		auto& map = translator->translator.translationMap;
		int applied = 0;
		for (auto& [_, entry] : s_staged) {
			const auto mapKey = InternExact(entry.key);
			auto mapValue = InternExact(entry.value);
			//Replaces rather than skips: a key migrated out of the engine-loaded file must take the Skyblivion text.
			if (auto existing = map.find(mapKey); existing != map.end()) {
				existing->second = std::move(mapValue);
			}
			else {
				map.insert({ mapKey, std::move(mapValue) });
			}
			++applied;
		}
		//Balances GetStateAddRef.
		translator->Release();
		return applied;
	}

	int TranslationService::Reload() {
		s_staged.clear();

		const auto language = CurrentLanguage();
		const auto folder = ResolveFolder(language);
		if (!folder) {
			Log::WARN("TranslationService: No folder at {}/<language>. Nothing loaded.", TranslationContract::StringsRoot);
			return 0;
		}

		//Sorted so load order is deterministic and an override file can be named to sort last.
		std::vector<std::filesystem::path> files;
		std::error_code error;
		for (const auto& entry : std::filesystem::directory_iterator(*folder, error)) {
			if (entry.is_regular_file(error) && ToLowerAscii(entry.path().extension().string()) == ".txt") {
				files.push_back(entry.path());
			}
		}
		std::sort(files.begin(), files.end());

		if (files.empty()) {
			Log::WARN("TranslationService: {} contains no .txt files.", folder->string());
			return 0;
		}

		for (const auto& file : files) {
			LoadFile(file);
		}

		const int applied = Apply();
		if (applied >= 0) {
			Log::INFO("TranslationService: {} file(s), {} key(s) applied from {}.", files.size(), applied, folder->string());
		}
		return applied;
	}

	RE::BSEventNotifyControl TranslationService::Sink::ProcessEvent(const SKSE::ModCallbackEvent* a_event,
		RE::BSTEventSource<SKSE::ModCallbackEvent>*) {
		if (a_event && a_event->eventName == TranslationContract::ModEvent::ReloadStrings) {
			//The mod event can arrive on a Papyrus thread. The translator and the HUD message belong on the main thread.
			SKSE::GetTaskInterface()->AddTask([] {
				const int applied = Reload();
				//<NEB>! This should be a game setting to make translations easier
				std::string notification = applied >= 0
					? std::format("Skyblivion: {} strings reloaded", applied)
					: std::string("Skyblivion: String reload failed (see log)");

				RE::SendHUDMessage::ShowHUDMessage(notification.c_str());
			});
		}
		return RE::BSEventNotifyControl::kContinue;
	}

}
