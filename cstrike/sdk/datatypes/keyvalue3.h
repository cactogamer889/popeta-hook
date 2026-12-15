#pragma once
// used: MEM_PAD, FindPattern
#include "../../utilities/memory.h"
// used: CRT::MemorySet (zero uninit alloc before SetTypeKV3 reads [rcx])
#include "../../utilities/crt.h"

#include "../../core/patterns.h"
struct KV3ID_t
{
	const char* szName;
	std::uint64_t unk0;
	std::uint64_t unk1;
};

class CKeyValues3
{
public:
	MEM_PAD(0x100);
	std::uint64_t uKey;
	void* pValue;
	MEM_PAD(0x8);

	void LoadFromBuffer(const char* szString);
	bool LoadKV3(CUtlBuffer* buffer);

	static CKeyValues3* CreateMaterialResource()
	{
		using fnSetTypeKV3 = CKeyValues3*(CS_FASTCALL*)(CKeyValues3*, unsigned int, unsigned int);
		static const fnSetTypeKV3 oSetTypeKV3 = reinterpret_cast<fnSetTypeKV3>(MEM::FindPattern(CLIENT_DLL, PATTERNS::SET_TYPE_KV3));

		#ifdef CS_PARANOID
		CS_ASSERT(oSetTypeKV3 != nullptr);
		#endif

		CKeyValues3* pKeyValue = new CKeyValues3[0x10];
		if (pKeyValue == nullptr)
			return nullptr;
		// SetTypeKV3 reads uninit [rcx] qword; HeapAlloc-backed operator new[] does not zero
		CRT::MemorySet(pKeyValue, 0, sizeof(CKeyValues3) * 0x10);
		if (oSetTypeKV3 == nullptr)
			return pKeyValue;
		return oSetTypeKV3(pKeyValue, 1U, 6U);
	}
};

