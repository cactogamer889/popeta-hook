#include "convars.h"

#include "interfaces.h"
#include "../sdk/interfaces/ienginecvar.h"
#include "../utilities/log.h"
#include "../core.h"
#include <chrono>
#include <ctime>

static inline void WriteConVarType(HANDLE hFile, const std::uint16_t nType)
{
	switch ((EConVarType)nType)
	{
	case EConVarType_Bool: ::WriteFile(hFile, CS_XOR("[bool] "), 7U, nullptr, nullptr); break;
	case EConVarType_Int16: ::WriteFile(hFile, CS_XOR("[int16] "), 8U, nullptr, nullptr); break;
	case EConVarType_UInt16: ::WriteFile(hFile, CS_XOR("[uint16] "), 9U, nullptr, nullptr); break;
	case EConVarType_Int32: ::WriteFile(hFile, CS_XOR("[int32] "), 8U, nullptr, nullptr); break;
	case EConVarType_UInt32: ::WriteFile(hFile, CS_XOR("[uint32] "), 9U, nullptr, nullptr); break;
	case EConVarType_Int64: ::WriteFile(hFile, CS_XOR("[int64] "), 8U, nullptr, nullptr); break;
	case EConVarType_UInt64: ::WriteFile(hFile, CS_XOR("[uint64] "), 9U, nullptr, nullptr); break;
	case EConVarType_Float32: ::WriteFile(hFile, CS_XOR("[float32] "), 10U, nullptr, nullptr); break;
	case EConVarType_Float64: ::WriteFile(hFile, CS_XOR("[float64] "), 10U, nullptr, nullptr); break;
	case EConVarType_String: ::WriteFile(hFile, CS_XOR("[string] "), 9U, nullptr, nullptr); break;
	case EConVarType_Color: ::WriteFile(hFile, CS_XOR("[color] "), 8U, nullptr, nullptr); break;
	case EConVarType_Vector2: ::WriteFile(hFile, CS_XOR("[vector2] "), 10U, nullptr, nullptr); break;
	case EConVarType_Vector3: ::WriteFile(hFile, CS_XOR("[vector3] "), 10U, nullptr, nullptr); break;
	case EConVarType_Vector4: ::WriteFile(hFile, CS_XOR("[vector4] "), 10U, nullptr, nullptr); break;
	case EConVarType_Qangle: ::WriteFile(hFile, CS_XOR("[qangle] "), 9U, nullptr, nullptr); break;
	default: ::WriteFile(hFile, CS_XOR("[unknown-type] "), 15U, nullptr, nullptr); break;
	}
}

static inline bool SafeStr(const char* s, std::size_t maxLen = 1024)
{
	if (s == nullptr) return false;
	__try { volatile char c = s[0]; (void)c; const std::size_t n = CRT::StringLength(s); return n > 0 && n < maxLen; }
	__except (1) { return false; }
}

static inline void SafeWriteCStr(HANDLE hFile, const char* s)
{
	__try { if (!SafeStr(s)) return; const std::size_t len = CRT::StringLength(s); ::WriteFile(hFile, s, static_cast<DWORD>(len), nullptr, nullptr); }
	__except (1) { }
}

static inline void WriteConVarValue(HANDLE hFile, CConVar* pConVar)
{
	switch ((EConVarType)pConVar->nType)
	{
	case EConVarType_Bool: { const char* v = pConVar->value.i1 ? CS_XOR("true") : CS_XOR("false"); ::WriteFile(hFile, v, static_cast<DWORD>(CRT::StringLength(v)), nullptr, nullptr); break; }
	case EConVarType_Int16: { CRT::String_t<32> v(CS_XOR("%d"), (int)pConVar->value.i16); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_UInt16: { CRT::String_t<32> v(CS_XOR("%u"), (unsigned)pConVar->value.u16); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_Int32: { CRT::String_t<32> v(CS_XOR("%d"), pConVar->value.i32); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_UInt32: { CRT::String_t<32> v(CS_XOR("%u"), pConVar->value.u32); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_Int64: { CRT::String_t<64> v(CS_XOR("%lld"), pConVar->value.i64); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_UInt64: { CRT::String_t<64> v(CS_XOR("%llu"), pConVar->value.u64); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_Float32: { CRT::String_t<64> v(CS_XOR("%g"), pConVar->value.fl); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_Float64: { CRT::String_t<64> v(CS_XOR("%g"), pConVar->value.db); ::WriteFile(hFile, v.Data(), static_cast<DWORD>(v.Length()), nullptr, nullptr); break; }
	case EConVarType_String: { SafeWriteCStr(hFile, pConVar->value.sz); break; }
	default: break;
	}
}

bool CONVAR::Dump(const wchar_t* wszFileName)
{
	wchar_t wszDumpFilePath[MAX_PATH];
	if (!CORE::GetWorkingPath(wszDumpFilePath))
		return false;
	CRT::StringCat(wszDumpFilePath, CS_XOR(L"\\"));
	CRT::StringCat(wszDumpFilePath, wszFileName);

	const HANDLE hOutFile = ::CreateFileW(wszDumpFilePath, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (hOutFile == INVALID_HANDLE_VALUE)
		return false;

	const std::time_t time = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	std::tm timePoint{};
	::localtime_s(&timePoint, &time);
	CRT::String_t<64> szTimeBuffer(CS_XOR("[%d-%m-%Y %T] Leerware | convars dump\n\n"), &timePoint);
	::WriteFile(hOutFile, szTimeBuffer.Data(), static_cast<DWORD>(szTimeBuffer.Length()), nullptr, nullptr);

	if (I::Cvar == nullptr) { ::CloseHandle(hOutFile); return false; }

	int nCount = 0;
	I::Cvar->ForEach([&](CConVar* pConVar)
	{
		__try
		{
			if (pConVar == nullptr || !SafeStr(pConVar->szName, 256))
				return;

			WriteConVarType(hOutFile, (std::uint16_t)pConVar->nType);
			SafeWriteCStr(hOutFile, pConVar->szName);
			::WriteFile(hOutFile, CS_XOR(" = "), 3U, nullptr, nullptr);
			WriteConVarValue(hOutFile, pConVar);
			::WriteFile(hOutFile, CS_XOR(" // "), 4U, nullptr, nullptr);
			SafeWriteCStr(hOutFile, pConVar->szDescription);
			::WriteFile(hOutFile, CS_XOR("\n"), 1U, nullptr, nullptr);
			++nCount;
		}
		__except (1) { }
	});

	CRT::String_t<64> szTotal(CS_XOR("\nresolved: %d\n"), nCount);
	::WriteFile(hOutFile, szTotal.Data(), static_cast<DWORD>(szTotal.Length()), nullptr, nullptr);
	::CloseHandle(hOutFile);
	L_PRINT(LOG_INFO) << CS_XOR("convars dumped: ") << nCount;
	return nCount > 0;
}

bool CONVAR::Setup()
{
	bool bSuccess = true;
	if (I::Cvar == nullptr)
		return false;

	m_pitch = I::Cvar->Find(CS_XOR("m_pitch")); bSuccess &= (m_pitch != nullptr);
	m_yaw = I::Cvar->Find(CS_XOR("m_yaw")); bSuccess &= (m_yaw != nullptr);
	sensitivity = I::Cvar->Find(CS_XOR("sensitivity")); bSuccess &= (sensitivity != nullptr);
	game_type = I::Cvar->Find(CS_XOR("game_type")); bSuccess &= (game_type != nullptr);
	game_mode = I::Cvar->Find(CS_XOR("game_mode")); bSuccess &= (game_mode != nullptr);
	mp_teammates_are_enemies = I::Cvar->Find(CS_XOR("mp_teammates_are_enemies")); bSuccess &= (mp_teammates_are_enemies != nullptr);
	mp_damage_scale_ct_head = I::Cvar->Find(CS_XOR("mp_damage_scale_ct_head")); bSuccess &= (mp_damage_scale_ct_head != nullptr);
	mp_damage_scale_t_head = I::Cvar->Find(CS_XOR("mp_damage_scale_t_head")); bSuccess &= (mp_damage_scale_t_head != nullptr);
	mp_damage_scale_ct_body = I::Cvar->Find(CS_XOR("mp_damage_scale_ct_body")); bSuccess &= (mp_damage_scale_ct_body != nullptr);
	mp_damage_scale_t_body = I::Cvar->Find(CS_XOR("mp_damage_scale_t_body")); bSuccess &= (mp_damage_scale_t_body != nullptr);
	sv_autobunnyhopping = I::Cvar->Find(CS_XOR("sv_autobunnyhopping")); bSuccess &= (sv_autobunnyhopping != nullptr);
	sv_jump_impulse = I::Cvar->Find(CS_XOR("sv_jump_impulse")); bSuccess &= (sv_jump_impulse != nullptr);
	sv_subtick_movement_view_angles = I::Cvar->Find(CS_XOR("sv_subtick_movement_view_angles")); bSuccess &= (sv_subtick_movement_view_angles != nullptr);
	sv_maxvelocity = I::Cvar->Find(CS_XOR("sv_maxvelocity")); bSuccess &= (sv_maxvelocity != nullptr);
	sv_maxunlag = I::Cvar->Find(CS_XOR("sv_maxunlag")); bSuccess &= (sv_maxunlag != nullptr);
	sv_quantize_movement_input = I::Cvar->Find(CS_XOR("sv_quantize_movement_input")); bSuccess &= (sv_quantize_movement_input != nullptr);
	sv_airaccelerate = I::Cvar->Find(CS_XOR("sv_airaccelerate")); bSuccess &= (sv_airaccelerate != nullptr);
	sv_accelerate = I::Cvar->Find(CS_XOR("sv_accelerate")); bSuccess &= (sv_accelerate != nullptr);
	sv_maxspeed = I::Cvar->Find(CS_XOR("sv_maxspeed")); bSuccess &= (sv_maxspeed != nullptr);
	weapon_accuracy_nospread = I::Cvar->Find(CS_XOR("weapon_accuracy_nospread")); bSuccess &= (weapon_accuracy_nospread != nullptr);
	cl_silencer_mode = I::Cvar->Find(CS_XOR("cl_silencer_mode")); bSuccess &= (cl_silencer_mode != nullptr);
	viewmodel_fov = I::Cvar->Find(CS_XOR("viewmodel_fov")); bSuccess &= (viewmodel_fov != nullptr);
	viewmodel_offset_x = I::Cvar->Find(CS_XOR("viewmodel_offset_x")); bSuccess &= (viewmodel_offset_x != nullptr);
	viewmodel_offset_y = I::Cvar->Find(CS_XOR("viewmodel_offset_y")); bSuccess &= (viewmodel_offset_y != nullptr);
	viewmodel_offset_z = I::Cvar->Find(CS_XOR("viewmodel_offset_z")); bSuccess &= (viewmodel_offset_z != nullptr);
	r_show_build_info = I::Cvar->Find(CS_XOR("r_show_build_info")); bSuccess &= (r_show_build_info != nullptr);
	r_fullscreen_gamma = I::Cvar->Find(CS_XOR("r_fullscreen_gamma")); bSuccess &= (r_fullscreen_gamma != nullptr);

	L_PRINT(bSuccess ? LOG_INFO : LOG_WARNING) << CS_XOR("convars resolved: ") << (bSuccess ? CS_XOR("ok") : CS_XOR("partial"));
	return bSuccess;
}
