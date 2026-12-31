#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"
#include "../../utilities/log.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	// SILENTWARE GetUserCmd (14202 call-sites): get_command_index(out) -> index-1
	// -> get_user_cmd_base(cmd_base_global, index) -> sequence @base+0x5C00
	// -> get_user_cmd(controller, sequence). O antigo tratava get_usercmd_base
	// (SetupCmd) como unsigned(controller): commandNumber lixo -> pCmd nulo/lixo
	// em CreateMove, matando TODAS as features de movimento.
	auto controller = CCSPlayerController::GetLocalPlayerController();
	if (!controller)
		return nullptr;

	using GetCommandIndexFn = void*(__fastcall*)(void*, int*);
	static auto get_command_index = reinterpret_cast<GetCommandIndexFn>(
		MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, "E8 ? ? ? ? 8B 8D ? ? ? ? 8D 51"), 1, 0));
	if (!get_command_index)
		return nullptr;

	int index = 0;
	get_command_index(controller, &index);
	int command_index = index - 1;
	if (command_index == -1)
		command_index = 0xFFFFFFFF;

	static void* cmd_base_address = *reinterpret_cast<void**>(
		MEM::ResolveRelativeAddress(MEM::FindPattern(CLIENT_DLL, "48 8B 0D ? ? ? ? E8 ? ? ? ? 48 8B CF 4C 8B E8"), 0x3, 0x7));
	if (!cmd_base_address)
		return nullptr;

	using GetUserCmdBaseFn = void*(__fastcall*)(void*, int);
	static auto get_user_cmd_base = reinterpret_cast<GetUserCmdBaseFn>(
		MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, "E8 ? ? ? ? 48 8B CF 4C 8B E8 44 8B B8"), 1, 0));
	if (!get_user_cmd_base)
		return nullptr;

	void* user_cmd_base = get_user_cmd_base(cmd_base_address, command_index);
	if (!user_cmd_base)
		return nullptr;

	DWORD sequence_number = *reinterpret_cast<DWORD*>(reinterpret_cast<std::uintptr_t>(user_cmd_base) + 0x5C00);

	using GetUserCmdFn = CUserCmd*(__fastcall*)(void*, DWORD);
	static auto get_user_cmd = reinterpret_cast<GetUserCmdFn>(
		MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, "E8 ? ? ? ? 48 8B 0D ? ? ? ? 45 33 E4 48 89 44 24"), 1, 0));
	if (!get_user_cmd)
		return nullptr;

	return get_user_cmd(controller, sequence_number);
}
