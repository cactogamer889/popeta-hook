#include "patterns.h"

namespace PATTERNS
{
	const char* const GET_MATRIX_FOR_VIEW = "40 53 48 83 EC 60 0F 29 74 24 50 0F 57 DB F3 0F"; // dump14202 GetMatricesForView verbatim
	// botox vp_grenade.cpp:70 / web.cpp:1535: lea rcx, [view matrix global] -> RelativeAddress(hit, 3, 7)
	const char* const VIEW_MATRIX = "48 8D 0D ? ? ? ? 48 C1 E0 06"; // dump14202 pViewMatrix verbatim
	// universal @client 0xCFEBA0 (1 hit) — bool CreateMove(CCSGOInput*, int, float, bool)
	const char* const CREATE_MOVE = "48 8B C4 4C 89 40 18 48 89 48 08 55 53 57 41 55";
	// botox patterns: 1 hit cada no client.dll atual (LevelInit rva 0xB932B0, LevelShutdown rva 0xB933B0 = xref de "map_shutdown")
	const char* const LEVEL_INIT = "48 89 74 24 10 57 48 83 EC 30 48 8B 0D FF 19 9B"; // dump14202 ClientModeShared_LevelInit verbatim (FF 19 9B tail kept as dump)
	const char* const LEVEL_SHUTDOWN = "48 83 EC 28 48 8B 0D ? ? ? ? 48 8D 15 0E 4C"; // dump14202 ClientModeShared_LevelShutdown verbatim
	const char* const OVERRIDE_VIEW = "40 53 57 48 83 EC 58 48 8B FA E8 ? ? ? ? 48"; // dump14202 OverrideView verbatim
	const char* const VALIDATE_INPUT = "48 89 5C 24 18 55 57 41 56 48 8D 6C 24 C9 48 81"; // dump14202 ValidateInput verbatim
	const char* const DRAW_OBJECT = "48 8B C4 4C 89 48 20 4C 89 40 18 88 50 10 48 89 48 08 55 48"; // dump14202 animatable_scene_object_update verbatim
	const char* const RENDER_BATCH_LIST = "4C 8B DC 53 48 81 EC D0 00 00 00 83 79 30 01 48"; // dump14202 render_batch_list verbatim
	const char* const DRAW_SCOPE_OVERLAY_CALL = "48 8B C4 53 57 48 83 EC 68 48 8B FA 44 0F 29 40"; // dump14202 DrawScopeOverlay fn-start; hook consumer direct (no GetAbsoluteAddress)
	const char* const GET_FOV_CALL = "48 89 5C 24 08 57 48 83 EC 20 48 83 79 38 00 48 8B F9"; // named14202 CCSPlayer_CameraServices::GetFOV fn-start; hook consumer direct

	// ponytail: SWAPCHAIN pattern removido — sem consumidor; swapchain vem de dummy device/vtable em interfaces.cpp.
	const char* const CSGO_INPUT = "48 8B 0D ? ? ? ? 4C 8D 47 14";
	const char* const GLOBAL_VARS = "48 89 15 ? ? ? ? 48 89 42";
	const char* const PVS_MANAGER = "48 8D 0D ? ? ? ? 33 D2 FF 50";
	const char* const GAME_TRACE_MANAGER = "48 8B 0D ? ? ? ? 48 8B D0 C7 44 24 ? 04 00 00 00 48 C7 44 24 ? 01 30 1C 00"; // dump14202 game_trace_manager verbatim

	const char* const RUN_PREDICTION = "40 55 41 56 48 83 EC 68 80 B9 00 01 00 00 00 8B";

	const char* const SERIALIZE_PARTIAL_TO_ARRAY = "48 89 5C 24 18 55 56 57 48 81 EC 90 00 00 00 48"; // dump14202 protobuf_serialize_to_array verbatim
	const char* const WRITE_MESSAGE = "48 89 5C 24 08 57 48 83 EC 20 48 BF";
	// cs2-universal-offsets build14201 serialize_move_crc (1 hit client.dll; our prefix had 5)
	const char* const SET_MESSAGE_DATA = "48 89 5C 24 20 55 56 57 48 83 EC 30 49 8B C0 48";

	const char* const TASER_PARTICLE_CALL = "E8 ? ? ? ? F3 0F 10 44 24 ? F3 0F 11 87 ? ? ? ? FF C3";
	// client DrawTaser fn (resolves [rcx+0x38] handle -> entity, calls particle mgr), 1 hit @client fo 0xD1AE40
	// (globals/displacements mudam a cada build: so o prologo estavel)
	const char* const TASER_PARTICLE_FN = "48 83 EC 58 8B 51 38 45 33 D2 83 FA FF 74 ? 4C";

	const char* const SET_TYPE_KV3 = "40 53 48 83 EC 30 80 FA 06 0F B6 C2 41 B9 16 00";
	const char* const LOAD_KEYVALUES = "48 89 5C 24 10 48 89 6C 24 18 48 89 7C 24 20 41 54 41 56 41 57 48 83 EC 50 4D 8B F9";
	const char* const LOAD_KV3 = "48 89 5C 24 08 57 48 83 EC 70 4C 8B D1 48 C7 C0";
	const char* const CREATE_MATERIAL = "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 81 EC 10 01 00 00 48 8B 05 ? ? ? ? 4C 8B F2 BA";
	const char* const FIND_KEYVAR = "48 89 5C 24 ? 57 48 81 EC ? ? ? ? 33 C0 8B DA";
	const char* const SET_MATERIAL_SHADER_TYPE = "48 89 5C 24 10 48 89 6C 24 18 56 57 41 54 41 56 41 57 48 81";
	const char* const SET_MATERIAL_FUNCTION = "48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 54 41 56 41 57 48 83 EC ? 0F B6 01 45 0F B6 F9 8B 2A 48 8B F9";

	// build 14202 cs2-sdk cusercmd.h: GetUserCmdSequence = manager()+0x5910; GetControllerCmd = slot lookup seq%150*0x440 (stride 1088)
	const char* const GET_COMMAND_INDEX_CALL = "48 83 EC 28 E8 ? ? ? ? 8B 80 10 59 00 00 48";
	const char* const GET_USER_CMD_BASE_CALL = "40 53 48 83 EC 20 8B DA E8 ? ? ? ? 4C 8B C0";
	const char* const GET_USER_CMD_BASE_OFFSET = "48 83 EC 28 E8 ? ? ? ? 8B 80 10 59 00 00 48";
	const char* const GET_USER_CMD_ARRAY = "40 53 48 83 EC 20 8B DA E8 ? ? ? ? 4C 8B C0";
	const char* const GET_LOCAL_PLAYER_CONTROLLER_CALL = "E8 ? ? ? ? 48 8B 0D ? ? ? ? 45 33 E4 48 89 44 24";
	const char* const SET_VIEW_ANGLE = "85 D2 75 3D 48 63 81 50 0B 00 00 F2 41 0F 10 00";
	const char* const GET_VIEW_ANGLES = "8B 0D ? ? ? ? 8B D3 E8 ? ? ? ? F2 0F 10 00 F2 0F 11";

	const char* const GET_BASE_ENTITY = "4C 8D 49 10 81 FA FE 7F 00 00 77 47 8B CA C1 F9";
	// cs2-universal-offsets build14201 CGameEntitySystem_GetLocalPlayerController (GetLocalControllerById), 1 hit @client 0x969FE0, array global 0x2536300
	const char* const GET_LOCAL_CONTROLLER_BY_ID = "48 83 EC 28 83 F9 FF 75 17 48 8B 0D ? ? ? ? 48 8D 54 24 30 48 8B 01 FF 90 10 03 00 00 8B 08 48 63 C1 4C 8D 05 B6 B6"; // dump14202 GetLocalControllerById verbatim
	// cs2-universal-offsets GetLocalControllerById/GetLocalPawn (LEA r8 pawn array), 1 hit @client 0x96A020
	const char* const GET_LOCAL_PAWN = "48 83 EC 28 83 F9 FF 75 17 48 8B 0D ? ? ? ? 48 8D 54 24 30 48 8B 01 FF 90 10 03 00 00 8B 08 48 63 C1 4C 8D 05 B6 B6";
	const char* const GET_SURFACE_DATA_CALL = "48 63 41 10 48 8B 0D ? ? ? ? 48 C1 E0 05 48";
	const char* const TRACE_SHAPE = "48 89 54 24 10 48 89 4C 24 08 55 53 56 57 41 54 41 56 41 57 48 8D AC 24 F0 DB FF FF"; // dump14202 TraceShape already equal
	const char* const CLIP_RAY_TO_ENTITY = "48 8B C4 48 89 58 18 55 56 57 41 54 41 56 48 83";
	const char* const HANDLE_BULLET_PENETRATION = "48 8B C4 44 89 48 20 48 89 50 10 48 89 48 08 55";
	const char* const TRACE_INIT = "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 0F B6 41 39 33 FF 24 C9 C7";
	const char* const CREATE_TRACE = "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 41 56 41 57 48 83 EC 40 F2 0F 10 02";
	// cs2-universal-offsets build14201 get_interp_amount(pawn): pawn!=null, flags [pawn+0x3F4], returns float
	const char* const GET_CLIENT_INTERP_AMOUNT_CALL = "40 53 48 83 EC 20 48 8B D9 48 8B 0D ? ? ? ? 48 83 C1 08";
	const char* const INIT_TRACE_INFO = "40 55 41 55 41 57 48 83 EC 30 4C 8B 3D ? ? ? ?";
	const char* const GET_TRACE_INFO = "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 48 81 EC 80 00 00 00 48 8B E9 0F 29";

	const char* const GET_HITBOX_SET = "48 89 5C 24 08 48 89 74 24 10 57 48 81 EC 40 01 00 00 8B DA 48 8B F9 E8 ? ? ? ? 48 8B F0 48";
	const char* const HITBOX_TO_WORLD_TRANSFORM = "48 89 5C 24 ? 55 57 41 54 41 56 41 57 48 83 EC";
	const char* const GET_BONE_FLAGS_CALL = "E8 ? ? ? ? 41 85 C5";
	const char* const GET_BONE_NAME = "85 D2 78 25 3B 91";
	const char* const GET_BONE_PARENT_CALL = "E8 ? ? ? ? 41 0F 10 14 3F 41 0F 10 5C 3F 10"; // dump14202 oGetBoneParent call-site verbatim
	const char* const CALC_WORLD_SPACE_BONES_CALL = "48 89 4C 24 08 55 53 56 57 41 54 41 55 41 56 41 57 B8 98 42"; // dump14202 CalculateWorldSpaceBones fn-start; consumer direct

	const char* const ADD_TO_REP_FIELD_CALL = "48 89 5C 24 08 57 48 83 EC 20 48 8B D9 48 8B FA 48 8B 49 10";
	const char* const SET_MESSAGE_FIELD_INT64_CALL = "E8 ? ? ? ? 48 89 45 ? 49 8D 8D";
	const char* const SET_MESSAGE_FIELD_FLOAT_CALL = "E8 ? ? ? ? 48 89 45 ? F3 0F 10 06";
	const char* const SET_MESSAGE_FIELD_UINT32_CALL = "E8 ? ? ? ? 48 89 43 ? 48 8B 43 ? F3 0F 10 45";
	const char* const SET_MESSAGE_FIELD_BOOL_CALL = "E8 ? ? ? ? 48 89 43 ? 8B 45";
	// cs2-universal-offsets build14201 CreateSubtickMoveStep (alloc 0x38 when rcx==nullptr)
	// botox c_user_cmd.cpp:120 callsite do CreateMaybeMessage<CSubtickMoveStep>, 1 hit @client 0xB580AC
	const char* const ADD_SUBTICK_MOVE_STEP_CALL = "E8 ? ? ? ? 48 8B D0 48 8B CF E8 ? ? ? ? 48 8B D0";
	// proto New factories (alloc size + ctor-call distinguished; 72B unique in client.dll build14201, disasm-verified field stores +0x18/+0x20/+0x28/+0x40)
	const char* const CREATE_QANGLE_MSG = "48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 28 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 88 8D C6 01";
	const char* const CREATE_VECTOR_MSG = "48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 28 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 28 83 C6 01";
	const char* const CREATE_INTERP = "48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 28 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 40 5F B3 01";
	const char* const CREATE_INTERPCL = "48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 20 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 00 5F B3 01";
	const char* const CREATE_INPUT_HISTORY_ENTRY = "48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 2D B9 78 00 00 00 E8 52 CC"; // dump14202 CCSGOInputHistoryEntryPB_New handled as fn-start in usercmd.h:453; note suffix kept from dump
	// AddInputHistoryEntry @client fo 0xCD9E70: fn(&csgoUserCmd, entry*, bool, viewInfo* (xmm3), float when, ptr) appends or allocs entry
	const char* const ADD_INPUT_HISTORY_ENTRY = "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 83 EC 40 4C 8B 51 38 45 0F"; // dump14202 AddInputHistoryEntry verbatim
	const char* const PARSE_SUBTICK_VIEWANGLES_CALL = "E8 ? ? ? ? 48 8B D0 49 8B CE E8 ? ? ? ? 4C 8B E0";

	const char* const FRAME_STAGE_NOTIFY = "48 89 5C 24 18 48 89 6C 24 20 57 48 83 EC 40 48";
	const char* const MOUSE_INPUT_ENABLED = "40 53 48 83 EC 20 80 B9 BC 0B 00 00 00 48 8B D9"; // dump14202 MouseInputEnabled verbatim (ref only; hook uses vtable23)
	const char* const RELATIVE_MOUSE_MODE = "48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 83 EC 20 0F B6 F2"; // dump14202 RelativeMouseMode verbatim
	const char* const ON_ADD_ENTITY = "48 89 74 24 10 57 48 83 EC 20 41 B9 FF 7F 00 00 41 8B C0 41 23 C1 48 8B F2 41 83 F8 FF 48 8B F9 44 0F 45 C8 41 81 F9 00 40 00 00 73 0D FF 81 20"; // already equal to dump add_entity family; kept
	const char* const ON_REMOVE_ENTITY = "48 89 74 24 10 57 48 83 EC 20 41 B9 FF 7F 00 00 41 8B C0 41 23 C1 48 8B F2 41 83 F8 FF 48 8B F9 44 0F 45 C8 41 81 F9 00 40 00 00 73 08 FF 89 20"; // dump14202 OnRemoveEntity verbatim (previous "41 83 FF 48 44 45" was corrupt/truncated, 0 hits)
}
