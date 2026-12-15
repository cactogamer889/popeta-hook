#pragma once

class CConVar;

namespace CONVAR
{
	bool Dump(const wchar_t* wszFileName);
	bool Setup();

	inline CConVar* m_pitch = nullptr;
	inline CConVar* m_yaw = nullptr;
	inline CConVar* sensitivity = nullptr;

	inline CConVar* game_type = nullptr;
	inline CConVar* game_mode = nullptr;

	inline CConVar* mp_teammates_are_enemies = nullptr;
	inline CConVar* mp_damage_scale_ct_head = nullptr;
	inline CConVar* mp_damage_scale_t_head = nullptr;
	inline CConVar* mp_damage_scale_ct_body = nullptr;
	inline CConVar* mp_damage_scale_t_body = nullptr;

	inline CConVar* sv_autobunnyhopping = nullptr;
	inline CConVar* sv_jump_impulse = nullptr;
	inline CConVar* sv_subtick_movement_view_angles = nullptr;
	inline CConVar* sv_maxvelocity = nullptr;
	inline CConVar* sv_maxunlag = nullptr;
	inline CConVar* sv_quantize_movement_input = nullptr;
	inline CConVar* sv_airaccelerate = nullptr;
	inline CConVar* sv_accelerate = nullptr;
	inline CConVar* sv_maxspeed = nullptr;
	inline CConVar* weapon_accuracy_nospread = nullptr;
	inline CConVar* cl_silencer_mode = nullptr;
	inline CConVar* viewmodel_fov = nullptr;
	inline CConVar* viewmodel_offset_x = nullptr;
	inline CConVar* viewmodel_offset_y = nullptr;
	inline CConVar* viewmodel_offset_z = nullptr;
	inline CConVar* r_show_build_info = nullptr;
	inline CConVar* r_fullscreen_gamma = nullptr;
}
