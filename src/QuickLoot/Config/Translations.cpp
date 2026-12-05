#include "Translations.h"

// Skyblivion edition, 2026-11-17 (new file): see Translations.h.

#include <format>

namespace QuickLoot::Config
{
	namespace
	{
		constexpr auto FILE_STEM = "QuickLootIE"sv;
		constexpr auto FALLBACK_LANGUAGE = "ENGLISH"sv;
		constexpr size_t MAX_FILE_BYTES = 8 * 1024 * 1024;

		std::string GameLanguage()
		{
			const auto* setting = RE::GetINISetting("sLanguage:General");

			if (setting && setting->GetType() == RE::Setting::Type::kString) {
				if (const char* language = setting->GetString(); language && *language) {
					return language;
				}
			}

			return std::string(FALLBACK_LANGUAGE);
		}

		std::string PathFor(std::string_view language)
		{
			return std::format("Interface\\Translations\\{}_{}.txt", FILE_STEM, language);
		}

		// Reads a translation file (UTF-16 LE with a byte order mark, like the game's own) through the
		// game's resource system, so it is found loose or inside an archive.
		bool ReadFile(const std::string& path, std::wstring& text)
		{
			RE::BSResourceNiBinaryStream file{ path };
			if (!file.good() || !file.stream) {
				return false;
			}

			std::vector<unsigned char> bytes{};
			unsigned char chunk[4096];

			while (bytes.size() < MAX_FILE_BYTES) {
				std::uint64_t read = 0;
				file.stream->DoRead(chunk, sizeof(chunk), read);

				if (read == 0 || read > sizeof(chunk)) {
					break;
				}

				bytes.insert(bytes.end(), chunk, chunk + read);
			}

			if (bytes.size() < 2 || bytes[0] != 0xFF || bytes[1] != 0xFE) {
				logger::error("{} is empty or not UTF-16 LE with a byte order mark. Not read.", path);
				return false;
			}

			text.clear();
			text.reserve(bytes.size() / 2);

			for (size_t i = 2; i + 1 < bytes.size(); i += 2) {
				text.push_back(static_cast<wchar_t>(bytes[i] | (bytes[i + 1] << 8)));
			}

			return true;
		}

		// The game's translator finds its entries by the exact spelling it interned. A BSFixedStringW
		// built from text is matched without regard to case and can come back as some earlier
		// spelling, so the text is interned with the translator's own function, which writes the
		// string pointer straight into the (pointer-sized) fixed string.
		RE::BSFixedStringW Intern(std::wstring& text)
		{
			RE::BSFixedStringW interned{};
			static_assert(sizeof(interned) == sizeof(wchar_t*));

			RE::BSScaleformTranslator::GetCachedString(reinterpret_cast<wchar_t**>(std::addressof(interned)), text.data(), 0);
			return interned;
		}

		struct Counts
		{
			int added = 0;
			int alreadyKnown = 0;
		};

		// Same line rules as SKSE's loader: a line is "$key<TAB>text", split at its last tab.
		Counts Apply(RE::BSScaleformTranslator& translator, const std::wstring& text)
		{
			auto& map = translator.translator.translationMap;
			Counts counts{};

			size_t position = 0;
			while (position < text.size()) {
				size_t end = text.find(L'\n', position);
				if (end == std::wstring::npos) {
					end = text.size();
				}

				std::wstring line = text.substr(position, end - position);
				position = end + 1;

				if (!line.empty() && line.back() == L'\r') {
					line.pop_back();
				}

				if (line.size() < 4 || line[0] != L'$') {
					continue;
				}

				const size_t tab = line.rfind(L'\t');
				if (tab == std::wstring::npos || tab < 2) {
					continue;
				}

				std::wstring keyText = line.substr(0, tab);
				std::wstring valueText = line.substr(tab + 1);

				RE::BSFixedStringW key = Intern(keyText);

				if (map.find(key) != map.end()) {
					counts.alreadyKnown++;
					continue;
				}

				map.emplace(std::move(key), Intern(valueText));
				counts.added++;
			}

			return counts;
		}
	}

	void Translations::Load()
	{
		const auto manager = RE::BSScaleformManager::GetSingleton();
		const auto loader = manager ? manager->loader : nullptr;
		RE::GPtr<RE::GFxTranslator> state{};

		if (loader) {
			state = loader->GetState<RE::GFxTranslator>(RE::GFxState::StateType::kTranslator);
		}

		const auto translator = state ? skyrim_cast<RE::BSScaleformTranslator*>(state.get()) : nullptr;

		if (!translator) {
			logger::warn("The game's translator is not available. The loot menu's labels will show their $ keys.");
			return;
		}

		std::string language = GameLanguage();
		std::string path = PathFor(language);
		std::wstring text{};

		if (!ReadFile(path, text)) {
			const bool isFallback = _stricmp(language.c_str(), FALLBACK_LANGUAGE.data()) == 0;
			const std::string fallbackPath = PathFor(FALLBACK_LANGUAGE);

			if (isFallback || !ReadFile(fallbackPath, text)) {
				logger::warn("No translation file {}. The loot menu's labels will show their $ keys.", path);
				return;
			}

			logger::info("No translation file for {}. Using {}.", language, fallbackPath);
			path = fallbackPath;
		}

		const auto counts = Apply(*translator, text);

		logger::info(
			"Translations from {}: {} added, {} already known to the game (read earlier by SKSE for a plugin file of the same name, or supplied by another mod)",
			path, counts.added, counts.alreadyKnown);
	}
}
