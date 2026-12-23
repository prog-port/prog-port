#pragma once
#include "Barrier.hpp"
#include "UI.hpp"



class FireRectF {
	RectF area;
	SecondsF t=1s;
	double timer;
	GIFPlayer image{ *FLAME_GIF };
public:
	FireRectF(Vec2 pos);
	~FireRectF() = default;
	void calculate_timer();
	RectF get_rect();
	double get_timer();
	SecondsF get_t();
	void update();
	void draw();
};
class FireAttack {
	Array<FireRectF> firerect;
	Texture* firecharge_texture;
	TexturedQuad firecharge_rotated;
	double fire_velocity = 5000;
	SecondsF fire_interval = 1.0s;
	SecondsF fire_add=0.1s ;
	double fire_interval_timer = 0;
	double fire_add_timer = 0;
	int32 count_fire = 1;
	int32 firepos_offset = 1;
	Vec2 fire_temp_pos;
	int32 have_firecharge=0;
	Optional<Vec2> firecharge_pos=none;
	Vec2 fire_temp_direction;
	bool fire_flag = false;
	
public:
	FireAttack();
	void calculate_time();
	void add_have_firecharge(int32 i);
	int32 get_have_firecharge();
	void firecharge_rotate(Vec2 dirction);
	void firecharge_update();
	Array<FireRectF> get_firerect();
	void firerect_add(Vec2 pos);
	void firerect_remove();
	void fire();
	Optional<Vec2> get_firecharge_pos();
	void fire_trigger(Vec2 pos, Vec2 direction);
	void update(Vec2 pos, Vec2 direction);
	void draw();
	void reset();
};

class SwordAttack {
	Optional<Line> attack_line=none;
	SecondsF attack_interval=0.2s;
	double attack_interval_timer=0;
	Texture* image;
	TexturedQuad image_rotated;
	Optional<Vec2> temp_dir=none;
	Vec2 pos;
	int32 offset=20;
	double area_theta=Math::Pi/2;
	double length=50*Math::Sqrt(2);
	int32 split=5;
	int32 split_index = 0;
	bool attack_flag = false;
	double split_interval;
	double first_theta;
	SecondsF index_update;
	double index_update_timer = 0;
	Optional<double> theta=none;
public:
	SwordAttack();
	Optional<Line> get_line();
	void sword_rotate();
	void calculate_theta();
	void time_update();
	void index_change();
	void index_reset();
	void attack_trigger( Vec2 dir);
	void line_update();
	void update(Vec2 p, Vec2 dir);
	void draw();
	void reset();
};

class AttackArea {
	Optional<Line> sword_area;
	Array<RectF> fire_area;
public:
	AttackArea(FireAttack& f, SwordAttack& s);
	Optional<Line> get_sword_area();
	Array<RectF> get_fire_area();

};


class Player {
	FireAttack fireattack;
	SwordAttack swordattack;
	Texture* arrow;
	RectF player_area;
	Vec2 pos;
	Vec2 initial_pos;
	double velocity = 300;
	double dt = 0;
	int32 score = 0;
	int32 maxhp = 5;
	int32 hp = 4;
	int32 power = 1;
	int32 light = 0;
	int32 cursor_r = 50;
	int32 money = 0;
	Vec2 cursor_diff;
	SecondsF short_invisible = 1s;
	double short_invisible_timer = 0;
	SecondsF knockback_time = 0.1s;
	int32 knockback_velocity = 500;
	Vec2 knockback_dir;
	bool knockback_flag=false;
	Msglog& msglog;
	Timer dead_timer{ 3s };
	Seconds dead_timer_ini{ 3s };
	GIFPlayer* current_image = nullptr;
public:
	Player(int32 initial_x, int32 initial_y,Msglog& m);
	void calculate_timer();
	void knockback();
	RectF get_player_area();
	Array<Point> get_fire_pos();
	int32 get_have_firecharge();
	void add_have_firecharge(int32 i);
	void go_up();
	void go_down();
	void go_left();
	void go_right();
	double get_dtvel();
	void calculate_cursordiff();
	void cursor_draw();
	void add_maxhp(int32 i);
	void add_hp(int32 i);
	void add_power(int32 i);
	void add_light(int32 i);
	void add_score(int32 i);
	void add_money(int32 i);
	void set_money(int32 i);
	int32 get_money();
	int32 get_score();
	int32 get_light();
	int32 get_power();
	int32 get_hp();
	int32 get_maxhp();
	Vec2 get_pos();
	Timer get_dead_timer();
	Seconds get_dead_timer_ini();
	void reset();
	void start_dead_timer();
	void change_x(double x);
	void change_y(double y);
	void update_playerarea();
	AttackArea get_attack_area();
	bool check_barrier(double dx,double dy, Array<Barrier>& barriers);
	void damaged(int32 i,Vec2 dir);
	void image_change();
	void update(double d);
	void draw(Rect maze);
};
