#pragma once

#include <cstddef>
#include <cstdint>

#include "../../core/patterns.h"
#include "../../utilities/memory.h"
#include "../datatypes/usercmd.h"

#define MULTIPLAYER_BACKUP 150

class CTinyMoveStepData
{
public:
	float flWhen; //0x0000
	MEM_PAD(0x4); //0x0004
	std::uint64_t nButton; //0x0008
	bool bPressed; //0x0010
	MEM_PAD(0x7); //0x0011
}; //Size: 0x0018
static_assert(sizeof(CTinyMoveStepData) == 0x18);

class CMoveStepButtons
{
public:
	std::uint64_t nKeyboardPressed; //0x0000
	std::uint64_t nMouseWheelheelPressed; //0x0008
	std::uint64_t nUnPressed; //0x0010
	std::uint64_t nKeyboardCopy; //0x0018
}; //Size: 0x0020
static_assert(sizeof(CMoveStepButtons) == 0x20);

class CExtendedMoveData : public CMoveStepButtons
{
public:
	float flForwardMove; //0x0020
	float flSideMove; //0x0024
	float flUpMove; //0x0028
	std::int32_t nMouseDeltaX; //0x002C
	std::int32_t nMouseDeltaY; //0x0030
	std::int32_t nAdditionalStepMovesCount; //0x0034
	CTinyMoveStepData tinyMoveStepData[12]; //0x0038
	Vector_t vecViewAngle; //0x0158
	std::int32_t nTargetHandle; //0x0164
}; //Size:0x0168

class CCSGOInput
{
public:
	// CS2 build 14201 (cs2-universal-offsets engine/ccsgoinput.h)
	static constexpr std::ptrdiff_t kInstanceRva = 0x2237210;      // pCSGOInput
	static constexpr std::ptrdiff_t kCreateMoveRva = 0xCFF7A0;
	static constexpr std::ptrdiff_t kGetViewAnglesRva = 0xB0297D;  // GetViewAngles
	static constexpr std::ptrdiff_t kSetViewAnglesRva = 0xB7B990;  // SetViewAngles
	static constexpr std::ptrdiff_t kViewAngles = 0x688;
	static constexpr std::ptrdiff_t kCommandNumber = 0xB50;
	static constexpr std::ptrdiff_t kUserCmds = 0xB58;
	static constexpr std::size_t kUserCmdStride = 0x440;

	MEM_PAD(0x250);
	bool bBlockShot;
	bool bInThirdPerson;
	MEM_PAD(0x6);
	QAngle_t angThirdPersonAngles;
	MEM_PAD(0x14);
	std::uint64_t nKeyboardPressed;
	std::uint64_t nMouseWheelheelPressed;
	std::uint64_t nUnPressed;
	std::uint64_t nKeyboardCopy;
	float flForwardMove;
	float flSideMove;
	float flUpMove;
	Vector2D_t nMousePos;
	std::int32_t SubticksCount;
	MEM_PAD(0x120);
	QAngle_t vecViewAngle; //0x0688 (kViewAngles; antigos usos liam pad ~0x3D4)
	std::int32_t nTargetHandle;
	MEM_PAD(0x230);
	std::int32_t nAttackStartHistoryIndex1;
	std::int32_t nAttackStartHistoryIndex2;
	std::int32_t nAttackStartHistoryIndex3;
	MEM_PAD(0x4);
	std::int32_t MessageSize;
	MEM_PAD(0xC);

	CUserCmd* GetUserCmd();

	void SetViewAngle(QAngle_t& angView)
	{
		using fnSetViewAngle = std::int64_t(CS_FASTCALL*)(void*, std::int32_t, QAngle_t&);
		static auto oSetViewAngle = reinterpret_cast<fnSetViewAngle>(MEM::FindPattern(CLIENT_DLL, PATTERNS::SET_VIEW_ANGLE));
#ifdef CS_PARANOID
		CS_ASSERT(oSetViewAngle != nullptr);
#endif
		if (oSetViewAngle)
			oSetViewAngle(this, 0, std::ref(angView));
	}

	QAngle_t GetViewAngles()
	{
		using fnGetViewAngles = std::int64_t(CS_FASTCALL*)(CCSGOInput*, std::int32_t);
		static auto oGetViewAngles = reinterpret_cast<fnGetViewAngles>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_VIEW_ANGLES));
#ifdef CS_PARANOID
		CS_ASSERT(oGetViewAngles != nullptr);
#endif
		if (oGetViewAngles)
			return *reinterpret_cast<QAngle_t*>(oGetViewAngles(this, 0));
		return *reinterpret_cast<QAngle_t*>(reinterpret_cast<std::uintptr_t>(this) + kViewAngles);
	}

	QAngle_t* GetViewAnglesPtr()
	{
		return reinterpret_cast<QAngle_t*>(reinterpret_cast<std::uintptr_t>(this) + kViewAngles);
	}
};
