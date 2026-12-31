#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"
#include "../../utilities/log.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	// GetUserCmd: get_command_index(out) -> index-1 -> get_usercmd_base
	// (dump cs2sdkpattern: "GetUserCmdSequence/SetupCmd", le seq @base+0x5910)
	// -> AutoMakeUserCmd (dump: "get_usercmd/GetControllerCmd", valida seq).
	// O antigo tratava get_usercmd_base como unsigned(controller):
	// commandNumber lixo -> pCmd nulo/lixo em CreateMove, matando tudo.
	// Os call-sites SILENTWARE sumiram na DLL atual; o dump so expoe as
	// funcoes AutoMakeUserCmd/get_usercmd_base e o manager 0x944840.
	// O cmd_base global (RVA 0x221EC70) e o getter por indice 0x9449D0
	// nao tem entrada no dump: resolvidos via GetUserCmdManager (0x944840),
	// que le esse global em [rip+0x18da405].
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

	// manager 0x944840: `mov r14,[rip+...] @+0x24` = cmd_base global.
	// ResolveRelativeAddress(fn+0x24,3,7) -> endereco do ponteiro global.
	static auto fnGetUserCmdManager = MEM::FindPattern(CLIENT_DLL, "41 56 41 57 48 83 EC 48 48 8D 54 24 68 E8 4E DB");
	if (!fnGetUserCmdManager)
		return nullptr;
	static void* cmd_base_address = *reinterpret_cast<void**>(
		MEM::ResolveRelativeAddress(fnGetUserCmdManager + 0x24, 0x3, 0x7));
	if (!cmd_base_address)
		return nullptr;

	using GetUserCmdBaseFn = void*(__fastcall*)(void*, int);
	// pattern comeca em `48 8B 0D disp E8 rel` (@+0x7); nPre=0x8 aponta p/ rel32
	// da call p/ RVA 0x9449D0. 0xB lia lixo como endereco -> crash ao entrar.
	static auto get_user_cmd_base = reinterpret_cast<GetUserCmdBaseFn>(
		MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, "48 8B 0D ? ? ? ? E8 ? ? ? ? 4C 8B F0 48 85 C0 74 ? 33 F6 8D 4F F8"), 0x8, 0));
	if (!get_user_cmd_base)
		return nullptr;

	void* user_cmd_base = get_user_cmd_base(cmd_base_address, command_index);
	if (!user_cmd_base)
		return nullptr;

	// dump get_usercmd_base le seq em [base+0x5910]; aqui lemos direto.
	DWORD sequence_number = *reinterpret_cast<DWORD*>(reinterpret_cast<std::uintptr_t>(user_cmd_base) + 0x5910);

	using GetUserCmdFn = CUserCmd*(__fastcall*)(void*, DWORD);
	static auto get_user_cmd = reinterpret_cast<GetUserCmdFn>(
		MEM::FindPattern(CLIENT_DLL, "40 53 48 83 EC 20 8B DA E8 ? ? ? ? 4C 8B C0"));
	if (!get_user_cmd)
		return nullptr;

	return get_user_cmd(controller, sequence_number);
}
