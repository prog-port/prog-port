#pragma once
#include "Object.hpp"
#include "Player.hpp"
#include "Barrier.hpp"

enum class EnemyColor {
	Red,
	Orange,
	Yellow,
	Green,
	Cyan,
	Blue,
	Purple
};
class Enemy:public Object {
protected:
	int32 height = 0;
	Player* player;
	Vec2 to_player;
	int32 velocity=0;
	Vec2 pos_vec;
	int32 hp = 0;
	int32 maxhp;
	int32 visible_r=0;
	Circle visible_area;
	double short_invisible_timer = 0;
	SecondsF short_invisible = 0.5s;
	Vec2 dx;
	bool barrier_flag = true;
	String break_string;
	int32 score = 0;
	double breaking_timer=0;
	SecondsF breaking;
	bool broke_flag=false;
	bool delete_flag = false;
	double move_interval_timer = 0;
	Seconds move_interval = 3s;
	Vec2 randomwalk;
public:
	Enemy(GameArea& g,Player& p);
	void touch();
	String get_break_string();
	Vec2 get_dx();
	void barrier_avoid(Array<Barrier>& barriers);
	void pos_to_pos_vec();
	void calculate_dir();
	void calculate_time();
	int32 get_hp();
	int32 get_maxhp();
	int32 get_score();
	void sub_hp(int32 i);
	void visiblearea_update();
	void notout();
	void changepos(Vec2 v);
	Vec2 get_posv();
	void check_barrier(Array<Barrier>& barriers);
	virtual void attack() = 0;
	virtual void move(Array<Barrier>& barriers)=0 ;
	virtual void update(Array<Barrier>& barriers)=0 ;
	virtual void draw() = 0;
	void update() override;
	bool get_delete_flag();
};

class Slime :public Enemy {
	GIFPlayer image;
	Optional<Vec2> knockback=none;
	Vec2 temp;
	Vec2 target;
	double knockback_length = 30;
	bool spawn_flag = true;
	double size;
	EnemyColor color;
public:
	Slime(GameArea& g, Player& p,int32 phase);
	void knockback_update();
	void start_knockback();
	void attack() override;
	void move(Array<Barrier>& barriers) override;
	void update(Array<Barrier>& barriers) override;
	void draw() override;
};
