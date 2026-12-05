#pragma once

// Skyblivion edition, 2026-11-25: built into Skyblivion.dll (changed with the author's permission).
// The patch code is copied into the trampoline here (CommonLib is built without SKSE_SUPPORT_XBYAK).

namespace QuickLoot::Util
{
	class HookUtil
	{
	public:
		HookUtil() = delete;
		~HookUtil() = delete;
		HookUtil(HookUtil const&) = delete;
		HookUtil(HookUtil const&&) = delete;
		HookUtil& operator=(HookUtil&) = delete;
		HookUtil& operator=(HookUtil&&) = delete;

		template <typename TPatch>
		static void WritePatch()
		{
			static_assert(std::is_base_of_v<Xbyak::CodeGenerator, TPatch>);

			constexpr uint64_t startOffset = TPatch::patchStart - TPatch::functionStart;
			constexpr uint64_t endOffset = TPatch::patchEnd - TPatch::functionStart;
			constexpr uint64_t size = endOffset - startOffset;
			static_assert(size >= 6);

			const REL::Relocation location{ REL::ID(TPatch::functionId), startOffset };
			REL::safe_fill(location.address(), REL::INT3, size);

			TPatch patch{};
			patch.ready();

			// What SKSE's Trampoline::allocate(Xbyak::CodeGenerator&) does, which this CommonLib build leaves out.
			auto& trampoline = SKSE::GetTrampoline();
			auto* const code = trampoline.allocate(patch.getSize());
			std::memcpy(code, patch.getCode(), patch.getSize());
			trampoline.write_branch<6>(location.address(), reinterpret_cast<std::uintptr_t>(code));
		}
	};
}
