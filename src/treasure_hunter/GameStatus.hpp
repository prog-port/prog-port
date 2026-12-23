#pragma once
#include "Common.hpp"



class GameStatus {
	double watch=0;
	Seconds deadline=60s;
	int32 diff;
	bool deadline_flag = false;
	int32 phase = 1;
	double phase_timer = 0;
	bool phase_changed = false;
	Rect time_bar{ -20,-20,WIDTH - 20,11 };
public:
	GameStatus();
	Rect get_timebar();
	void add_time(Seconds i);
	void timer_update();
	void phase_count();
	bool get_phase_changed();
	int32 get_phase();
	void calculate_diff();
	void game_isend();
	bool get_deadline_flag();
	void reset();
	void draw();
	void update();
};
