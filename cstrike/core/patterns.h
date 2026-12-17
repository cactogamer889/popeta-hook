#pragma once

namespace PATTERNS
{
	// hooks

	// hooks (vtable->pattern)
	extern const char* const FRAME_STAGE_NOTIFY;
	extern const char* const MOUSE_INPUT_ENABLED;
	extern const char* const RELATIVE_MOUSE_MODE;
	extern const char* const ON_ADD_ENTITY;
	extern const char* const ON_REMOVE_ENTITY;
	extern const char* const GET_MATRIX_FOR_VIEW;
	extern const char* const VIEW_MATRIX;
	extern const char* const CREATE_MOVE;
	extern const char* const LEVEL_INIT;
	extern const char* const LEVEL_SHUTDOWN;
	extern const char* const OVERRIDE_VIEW;
	extern const char* const VALIDATE_INPUT;
	extern const char* const DRAW_OBJECT;
	extern const char* const RENDER_BATCH_LIST;
	extern const char* const DRAW_SCOPE_OVERLAY_CALL;
	extern const char* const GET_FOV_CALL;

	// interfaces / globals
	extern const char* const SWAPCHAIN;
	extern const char* const CSGO_INPUT;
	extern const char* const GLOBAL_VARS;
	extern const char* const PVS_MANAGER;
	extern const char* const GAME_TRACE_MANAGER;

	// prediction
	extern const char* const RUN_PREDICTION;

	// CRC / subtick
	extern const char* const SERIALIZE_PARTIAL_TO_ARRAY;
	extern const char* const WRITE_MESSAGE;
	extern const char* const SET_MESSAGE_DATA;

	// visuals
	extern const char* const TASER_PARTICLE_CALL;
	extern const char* const TASER_PARTICLE_FN;

	// keyvalues/material
	extern const char* const SET_TYPE_KV3;
	extern const char* const LOAD_KEYVALUES;
	extern const char* const LOAD_KV3;
	extern const char* const CREATE_MATERIAL;
	extern const char* const FIND_KEYVAR;
	extern const char* const SET_MATERIAL_SHADER_TYPE;
	extern const char* const SET_MATERIAL_FUNCTION;

	// usercmd/input
	extern const char* const GET_COMMAND_INDEX_CALL;
	extern const char* const GET_USER_CMD_BASE_CALL;
	extern const char* const GET_USER_CMD_BASE_OFFSET;
	extern const char* const GET_USER_CMD_ARRAY;
	extern const char* const GET_LOCAL_PLAYER_CONTROLLER_CALL;
	extern const char* const SET_VIEW_ANGLE;
	extern const char* const GET_VIEW_ANGLES;

	// entity/trace
	extern const char* const GET_BASE_ENTITY;
	extern const char* const GET_LOCAL_CONTROLLER_BY_ID;
	extern const char* const GET_LOCAL_PAWN;
	extern const char* const GET_SURFACE_DATA_CALL;
	extern const char* const TRACE_SHAPE;
	extern const char* const CLIP_RAY_TO_ENTITY;
	extern const char* const HANDLE_BULLET_PENETRATION;
	extern const char* const TRACE_INIT;
	extern const char* const CREATE_TRACE;
	extern const char* const GET_CLIENT_INTERP_AMOUNT_CALL;
	extern const char* const INIT_TRACE_INFO;
	extern const char* const GET_TRACE_INFO;

	// entity bones/hitboxes
	extern const char* const GET_HITBOX_SET;
	extern const char* const HITBOX_TO_WORLD_TRANSFORM;
	extern const char* const GET_BONE_FLAGS_CALL;
	extern const char* const GET_BONE_NAME;
	extern const char* const GET_BONE_PARENT_CALL;
	extern const char* const CALC_WORLD_SPACE_BONES_CALL;

	// subtick/usercmd helpers
	extern const char* const ADD_TO_REP_FIELD_CALL;
	extern const char* const SET_MESSAGE_FIELD_INT64_CALL;
	extern const char* const SET_MESSAGE_FIELD_FLOAT_CALL;
	extern const char* const SET_MESSAGE_FIELD_UINT32_CALL;
	extern const char* const SET_MESSAGE_FIELD_BOOL_CALL;
	extern const char* const ADD_SUBTICK_MOVE_STEP_CALL;
	extern const char* const PARSE_SUBTICK_VIEWANGLES_CALL;
	extern const char* const CREATE_QANGLE_MSG;
	extern const char* const CREATE_VECTOR_MSG;
	extern const char* const CREATE_INTERP;
	extern const char* const CREATE_INTERPCL;
	extern const char* const CREATE_INPUT_HISTORY_ENTRY;
	extern const char* const ADD_INPUT_HISTORY_ENTRY;
}
