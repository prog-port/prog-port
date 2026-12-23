#include "Objects.hpp"

Objects::Objects(GameArea& ga, Player& p,Msglog& m,GameStatus& gs) :gamearea(ga), player(p),msglog(m),gamestatus(gs) {
	
	is << Item{ gamearea,player };
	
	ts << Treasure{ gamearea,player };
	
	bs << Barrier{ gamearea,player.get_player_area()};

	ss << Slime{ gamearea,player,gamestatus.get_phase()};
}

void Objects::damage_log(Barrier& b) {
	if (msglog.get_string() != b.get_string()) {
		msglog.change_string(b.get_string());
	}
	msglog.set_hpbar(b.get_maxhp(), b.get_hp());
}

void Objects::damage_log(Slime& s) {
	if (msglog.get_string() != s.get_string()) {
		msglog.change_string(s.get_string());
	}
	msglog.set_hpbar(s.get_maxhp(), s.get_hp());
}

void Objects::add_barrier() {
    Barrier temp{ gamearea,player.get_player_area()};
	for (auto&& b : bs) {
		if (b.get_area().intersects(temp.get_area())) {
			add_barrier();
			break;
		}
	}
    bs << temp;
}

void Objects::calculate_timer() {
	const double dt = Scene::DeltaTime();
	item_repop_timer += dt;
	treasure_repop_timer += dt;
	barrier_repop_timer += dt;
	slime_repop_timer += dt;
}

void Objects::remove_barrier(int32 i) {
    if (bs.size() > i) {
		player.add_score(bs[i].get_score());
		msglog.change_string(bs[i].get_break_string());
        bs.erase(bs.begin() + i);
    }
}

void Objects::add_item() {
	is << Item{ gamearea,player };
	
}

void Objects::remove_item(int32 i) {
	if (is.size() > i) {
		is.erase(is.begin() + i);
	}
}

void Objects::add_treasure() {
	ts << Treasure{ gamearea,player };
}

void Objects::remove_treasure(int32 i) {
	if (ts.size() > i) {
		ts.erase(ts.begin() + i);
	}
}
void Objects::add_slime() {
	ss << Slime{ gamearea,player ,gamestatus.get_phase()};
}

void Objects::remove_slime(int32 i) {
	if (ss.size() > i) {
		player.add_score(ss[i].get_score());
		msglog.change_string(ss[i].get_break_string());
		ss.erase(ss.begin() + i);
	}
}

void Objects::slime_notonbarriers() {
	for (auto&& s : ss) {
		for (auto&& b : bs) {
			Rect s_area = s.get_area();
			Rect b_area = b.get_area();
			double dx = s.get_dx().x;
			double dy = s.get_dx().y;
			if (s_area.movedBy(dx, 0).intersects(b_area)) {
				s.changepos(s.get_posv() + Vec2{ dx,0 });
			}
			if (s_area.movedBy(0, dy).intersects(b_area)) {
				s.changepos(s.get_posv() + Vec2{ 0,dy });
			}
		}
	}
}

Array<Barrier> Objects::get_barriers() {
    return bs;
}
void Objects::reset() {
	bs.clear();
	is.clear();
	ts.clear();
	ss.clear();
	breaking_timer.reset();
	item_repop_timer = 0;
	treasure_repop_timer = 0;
	barrier_repop_timer = 0;
	slime_repop_timer = 0;
	is << Item{ gamearea,player };

	ts << Treasure{ gamearea,player };

	bs << Barrier{ gamearea,player.get_player_area() };

	ss << Slime{ gamearea,player,gamestatus.get_phase() };
	ss << Slime{ gamearea,player,gamestatus.get_phase() };
}
void Objects::update() {
	calculate_timer();
	//slime_notonbarriers();
	RectF player_area = player.get_player_area();
	if (SecondsF{item_repop_timer}>item_repop) {
		add_item();
		item_repop_timer=0;
	}

	if (SecondsF{treasure_repop_timer}>treasure_repop) {
		add_treasure();
		treasure_repop_timer=0;
	}
	if (SecondsF{barrier_repop_timer}>barrier_repop) {
		add_barrier();
		barrier_repop_timer = 0;
	}
	if (SecondsF{ slime_repop_timer } > slime_repop) {
		add_slime();
		slime_repop_timer = 0;
	}
	
	for (int32 i = 0; i < is.size();i++) {
		if (player_area.intersects(is[i].get_area())) {
			is[i].update();
			msglog.change_string(is[i].get_string());
			remove_item(i);
		}
	}
	

	for (int32 i = 0; i < ts.size(); i++) {
		ts[i].gif_update();
		
		if (player_area.intersects(ts[i].get_area())) {
			ts[i].update();
			msglog.change_string(ts[i].get_string());
			remove_treasure(i);
			
		}
	}
	AttackArea temp = player.get_attack_area();
	for (int32 i = 0; i < bs.size(); i++) {
		bs[i].update();
		
		for (auto&& r : temp.get_fire_area()) {
			if (r.intersects(bs[i].get_area())) {
				bs[i].sub_hp(1);
				damage_log(bs[i]);
			}
		}
		if (temp.get_sword_area()&&temp.get_sword_area()->intersects(bs[i].get_area())) {
			bs[i].sub_hp(player.get_power());
			damage_log(bs[i]);
		}
		if (bs[i].get_delete_flag()) {
			remove_barrier(i);
			i--;
		}
	}
	for (int32 i = 0; i < ss.size(); i++) {
		ss[i].update(bs);
		for (auto&& r : temp.get_fire_area()) {
			if (r.intersects(ss[i].get_area())) {
				ss[i].sub_hp(1);
				ss[i].start_knockback();
				damage_log(ss[i]);
			}
		}
		if (temp.get_sword_area()&&temp.get_sword_area()->intersects(ss[i].get_area())) {
			ss[i].sub_hp(player.get_power());
			ss[i].start_knockback();
			damage_log(ss[i]);
		}
		if (ss[i].get_delete_flag()) {
			remove_slime(i);
			i--;
		}
	}
}
void Objects::draw() {
    for (auto&& b : bs) {
        b.draw();
    }
	for (auto&& i : is) {
		i.draw();
	}
	for (auto&& t : ts) {
		t.draw();
	}
	for (auto&& s : ss) {
		s.draw();
	}
}
