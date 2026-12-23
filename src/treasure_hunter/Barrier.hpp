#pragma once
#include "Object.hpp"


class Barrier :public Object {
	const Texture* rock;
	String break_string;
	TextureRegion rock_broken;
	Optional<Point> tl=none;
	Optional<Point> tr=none;
	Optional<Point> bl=none;
	Optional<Point> br=none;
	int32 break_offset = 0;
	double breaking_timer = 0;
	int32 velocity = 200;
	SecondsF breaking = 0.2s;
	int32 maxhp;
	int32 hp;
	int32 score;
	bool broke_flag = false;
	bool delete_flag = false;
	bool spawn_flag = true;
	double damage_interval_timer = 0;
	SecondsF damage_interval = 0.5s;
public:
	Barrier(GameArea& gamearea,RectF player_area);
	~Barrier() = default;
	int32 get_maxhp();
	int32 get_hp();
	void sub_hp(int32 i);
	void update();
	int32 get_score();
	String get_break_string();
	void draw();
	bool get_delete_flag();
};

