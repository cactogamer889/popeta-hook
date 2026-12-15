#pragma once
#include "../../utilities/memory.h"
#include "../../utilities/fnv1a.h"
#include "../datatypes/color.h"
#include "../datatypes/vector.h"
#include "../datatypes/qangle.h"
#include <cstdint>

using CVarDLLIdentifier_t = int;

enum EConVarType : short
{
	EConVarType_Bool = 0,
	EConVarType_Int16,
	EConVarType_UInt16,
	EConVarType_Int32,
	EConVarType_UInt32,
	EConVarType_Int64,
	EConVarType_UInt64,
	EConVarType_Float32,
	EConVarType_Float64,
	EConVarType_String,
	EConVarType_Color,
	EConVarType_Vector2,
	EConVarType_Vector3,
	EConVarType_Vector4,
	EConVarType_Qangle,
	EConVarType_MAX
};

union CVValue_t
{
	bool i1;
	short i16;
	unsigned short u16;
	int i32;
	unsigned int u32;
	long long i64;
	unsigned long long u64;
	float fl;
	double db;
	const char* sz;
	Color_t clr;
	Vector2D_t vec2;
	Vector_t vec3;
	Vector4D_t vec4;
	QAngle_t ang;
};

// cs2-universal-offsets dumper (tier0 CCvar): name@0 desc@0x20 type@0x28(u16) flags@0x30 value@0x58
class CConVar
{
public:
	const char* szName;          // 0x00
	MEM_PAD(0x18);               // 0x08
	const char* szDescription;   // 0x20
	std::uint16_t nType;         // 0x28
	MEM_PAD(0x2);                // 0x2A
	std::uint32_t nRegistered;   // 0x2C
	std::uint32_t nFlags;        // 0x30
	MEM_PAD(0x24);               // 0x34
	CVValue_t value;             // 0x58

	template <typename T> T Get() const { return *reinterpret_cast<const T*>(&value); }
};

struct ConVarListElement_t
{
	CConVar* pConVar;      // 0x0
	std::uint16_t nPrev;   // 0x8
	std::uint16_t nNext;   // 0xA
	MEM_PAD(0x4);          // 0xC
};
static_assert(sizeof(ConVarListElement_t) == 0x10);

class IEngineCVar
{
public:
	CConVar* Find(const char* szName)
	{
		if (szName == nullptr || szName[0] == '\0')
			return nullptr;
		auto* pBase = *reinterpret_cast<ConVarListElement_t**>(reinterpret_cast<std::uintptr_t>(this) + 0x50);
		const std::uint16_t nHead = *reinterpret_cast<std::uint16_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x58);
		if (pBase == nullptr || nHead == 0xFFFF)
			return nullptr;
		for (std::uint16_t i = nHead, guard = 0; i != 0xFFFF && guard < 20000; i = pBase[i].nNext, ++guard)
		{
			CConVar* pCvar = pBase[i].pConVar;
			if (pCvar == nullptr || pCvar->szName == nullptr)
				continue;
			bool same = true;
			for (int k = 0;; ++k)
			{
				const char a = szName[k];
				const char b = pCvar->szName[k];
				if (a != b) { same = false; break; }
				if (a == '\0') break;
			}
			if (same)
				return pCvar;
		}
		return nullptr;
	}

	CConVar* Find(const FNV1A_t uHash)
	{
		auto* pBase = *reinterpret_cast<ConVarListElement_t**>(reinterpret_cast<std::uintptr_t>(this) + 0x50);
		const std::uint16_t nHead = *reinterpret_cast<std::uint16_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x58);
		if (pBase == nullptr || nHead == 0xFFFF)
			return nullptr;
		for (std::uint16_t i = nHead, guard = 0; i != 0xFFFF && guard < 20000; i = pBase[i].nNext, ++guard)
		{
			CConVar* pCvar = pBase[i].pConVar;
			if (pCvar == nullptr || pCvar->szName == nullptr)
				continue;
			if (FNV1A::Hash(pCvar->szName) == uHash)
				return pCvar;
		}
		return nullptr;
	}

	template <typename F>
	void ForEach(F&& fn)
	{
		auto* pBase = *reinterpret_cast<ConVarListElement_t**>(reinterpret_cast<std::uintptr_t>(this) + 0x50);
		const std::uint16_t nHead = *reinterpret_cast<std::uint16_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x58);
		if (pBase == nullptr || nHead == 0xFFFF)
			return;
		for (std::uint16_t i = nHead, guard = 0; i != 0xFFFF && guard < 30000; i = pBase[i].nNext, ++guard)
		{
			CConVar* pCvar = pBase[i].pConVar;
			if (pCvar != nullptr)
				fn(pCvar);
		}
	}

	void UnlockHiddenCVars() { }
};
