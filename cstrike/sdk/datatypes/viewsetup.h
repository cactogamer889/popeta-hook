#pragma once

#include <cstddef>
#include <cstdint>

// used: mem_pad
#include "../../utilities/memory.h"
// used: vector_t
#include "vector.h"
// used: qangle_t
#include "qangle.h"

// @note: offsets from botox valve/structs/c_view_setup.h (Fov 0x498, Origin 0x4A0, Angles 0x4B8)
// + client.dll ClientModeCSNormal::OverrideView writes Origin @0x4A0, Angles @0x4B8 (confirmed by disasm)
// + botox core/features/view/view.cpp k_setup_aspect 0x4D4, k_setup_flags 0x551 (explicit aspect = bit 1)
class CViewSetup
{
public:
	MEM_PAD(0x498);
	float flFov; // 0x0498
	float flFovViewmodel; // 0x049C
	Vector_t vecOrigin; // 0x04A0
	MEM_PAD(0xC); // 0x04AC
	QAngle_t angView; // 0x04B8
	MEM_PAD(0x10); // 0x04C4
	float flAspectRatio; // 0x04D4
	MEM_PAD(0x79); // 0x04D8
	std::uint8_t nFlags; // 0x0551
};
