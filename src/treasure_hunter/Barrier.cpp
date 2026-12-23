#include "Barrier.hpp"


Barrier::Barrier(GameArea& gamearea,RectF player_area) :Object{ gamearea } {
	width = Random(20, 100);
	break_offset += width/5;
	hp = Random(1, 10);
	maxhp = hp;
	score=Random(1, 50);
	string = U"石: 壊すとランダムで{}~{}点"_fmt(1, 50);
	break_string = U"石を壊した {}点獲得"_fmt(score);
	do {
		pos = Point{ Random(width,gamearea.get_maze().w - width),Random(width,gamearea.get_maze().w - width) };
		set_width_height(width, width);
	} while (area.intersects(player_area));
	rock = ROCK_TEXTURE.get();
	rock_broken = ROCK_BROKEN_TEXTURE.get()->resized(width / 2);
}


int32 Barrier::get_maxhp() {
	return maxhp;
}
int32 Barrier::get_hp() {
	return hp;
}
int32 Barrier::get_score() {
	return score;
}

String Barrier::get_break_string() {
	return break_string;
}

void Barrier::sub_hp(int32 i) {
	if (SecondsF{ damage_interval_timer } > damage_interval) {
		hp -= i;
		damage_interval_timer = 0;
	}
}

void Barrier::update() {
	const double dt = Scene::DeltaTime();
	damage_interval_timer += dt;
	if (hp <= 0) {
		broke_flag = true;
	}
	if (broke_flag) {
		if (not tl && not tr && not bl && not br) {
			tl = Point{ pos.x - break_offset,pos.y - break_offset };
			tr = Point{ pos.x + break_offset,pos.y - break_offset };
			bl = Point{ pos.x - break_offset,pos.y + break_offset };
			br = Point{ pos.x + break_offset,pos.y + break_offset };
		}
		else {
			if (SecondsF{ breaking_timer } > breaking) {
				delete_flag = true;
			}
			else {
				breaking_timer += dt;
				tl->moveBy(-velocity * dt, -velocity * dt);
				tr->moveBy(velocity * dt, -velocity * dt);
				bl->moveBy(-velocity * dt, velocity * dt);
				br->moveBy(velocity * dt, velocity * dt);
			}
		}
	}
}

void Barrier::draw(){
	const ScopedRenderStates2D rs{ SamplerState::ClampNearest };
	if (SecondsF{ damage_interval_timer } < damage_interval && not broke_flag && not spawn_flag) {
		double p = damage_interval_timer * 4 / (damage_interval.count());
		while (p > 1) {
			p -= 1;
		}
		ColorF color{ 1,1,1,p };
		const ScopedColorMul2D colorMul{ color };
		rock->fitted(area.size).draw(pos);
	}
	else if (spawn_flag) {
		if (SecondsF{ damage_interval_timer } > damage_interval) {
			spawn_flag = false;
		}
	}
	else if (broke_flag) {
		rock_broken.rotated(Math::Pi * 3 / 2).draw(*tl);
		rock_broken.rotated(Math::Pi).draw(*bl);
		rock_broken.rotated(Math::Pi / 2).draw(*br);
		rock_broken.draw(*tr);

	}
	else {
		rock->fitted(area.size).draw(pos);
	}
}

bool Barrier::get_delete_flag() {
	return delete_flag;
}



