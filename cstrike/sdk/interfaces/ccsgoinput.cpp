#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"
#include "../../utilities/log.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	// GetUserCmd (call-sites atuais): get_command_index(out) -> index-1
	// -> get_user_cmd_base(cmd_base_global, index) -> sequence @base+0x5910
	// -> get_user_cmd(controller, sequence). O antigo tratava get_usercmd_base
	// (SetupCmd) como unsigned(controller): commandNumber lixo -> pCmd nulo/lixo
	// em CreateMove, matando TODAS as features de movimento.
	// Os 3 call-sites SILENTWARE (14202) nao casam mais na DLL atual
	// (16/12/2026); equivalentes achados via xrefs p/ 0x944840/0x9449D0/0x944800
	// e conferidos 1x cada: global RVA 0x221EC70, seq @+0x5910.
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
		MEM::ResolveRelativeAddress(MEM::FindPattern(CLIENT_DLL, "48 8B 0D ? ? ? ? E8 ? ? ? ? 48 8B CF 4C 8B F8 44 8B B0 10 59 00 00"), 0x3, 0x7));
	if (!cmd_base_address)
		return nullptr;

	using GetUserCmdBaseFn = void*(__fastcall*)(void*, int);
	static auto get_user_cmd_base = reinterpret_cast<GetUserCmdBaseFn>(
		MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, "48 8B 0D ? ? ? ? E8 ? ? ? ? 4C 8B F0 48 85 C0 74 ? 33 F6 8D 4F F8"), 0xB, 0));
	if (!get_user_cmd_base)
		return nullptr;

	void* user_cmd_base = get_user_cmd_base(cmd_base_address, command_index);
	if (!user_cmd_base)
		return nullptr;

	DWORD sequence_number = *reinterpret_cast<DWORD*>(reinterpret_cast<std::uintptr_t>(user_cmd_base) + 0x5910);

	using GetUserCmdFn = CUserCmd*(__fastcall*)(void*, DWORD);
	static auto get_user_cmd = reinterpret_cast<GetUserCmdFn>(
		MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, "8B D7 49 8B CE E8 ? ? ? ? 48 85 C0 74 ? 83 B8 88 00 00 00 00"), 5, 0));
	if (!get_user_cmd)
		return nullptr;

	return get_user_cmd(controller, sequence_number);
}
