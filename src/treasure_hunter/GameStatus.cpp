#include "GameStatus.hpp"

#include "Common.hpp"

GameStatus::GameStatus() {
	diff = deadline.count() - watch;
}

Rect GameStatus::get_timebar() {
	return time_bar;
}

void GameStatus::add_time(Seconds i) {
	deadline += i;
}
void GameStatus::timer_update() {
	watch += Scene::DeltaTime();
	phase_timer += Scene::DeltaTime();
}
void GameStatus::phase_count() {
	if (phase_timer>30) {
		phase_timer = 0;
		phase += 1;
		phase_changed = true;
	}
	else {
		phase_changed = false;
	}
}
bool GameStatus::get_phase_changed() {
	return phase_changed;
}
int32 GameStatus::get_phase() {
	return phase;
}
void GameStatus::calculate_diff() {
	diff = deadline.count() - watch;
}

void GameStatus::game_isend() {
	if (watch > deadline.count()) {
		deadline_flag = true;
	}
}

bool GameStatus::get_deadline_flag() {
	return deadline_flag;
}

void GameStatus::reset() {
	watch = 0;
	deadline = 60s;
	deadline_flag = false;
	phase_changed = false;
	phase_timer = 0;
	phase = 1;
	diff = deadline.count() - watch;
}

void GameStatus::draw() {
	time_bar.draw();
	for (int32 i = 0; i < diff / 60 +1;i++) {
		if (i == diff / 60 - 1) {
			RectF{ -20,-17,(WIDTH - 20),5 }.draw(HSV{ i * 60 });
		}
		else if (i == diff / 60) {
			RectF{ -20,-17,(WIDTH - 20) * (diff % 60) / 60,5 }.draw(HSV{ i * 60 });
		}
		
	}
	
}

void GameStatus::update() {
	timer_update();
	calculate_diff();
	phase_count();
	game_isend();
}
