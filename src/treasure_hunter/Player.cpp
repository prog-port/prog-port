#include "Player.hpp"



FireRectF::FireRectF(Vec2 pos) {
	area = RectF{ Arg::center(pos),32 };
	timer = 0;
}
RectF FireRectF::get_rect() {
	return area;
}
void FireRectF::calculate_timer() {
	timer += Scene::DeltaTime();
}
double FireRectF::get_timer() {
	return timer;
}
SecondsF FireRectF::get_t() {
	return t;
}
void FireRectF::draw() {
	image.draw(area.tl());
}
void FireRectF::update() {
	calculate_timer();
	image.update();
	
}
FireAttack::FireAttack() {
	firecharge_texture = FIRE_CHARGE_TEXTURE.get();
}

void FireAttack::add_have_firecharge(int32 i) {
	have_firecharge += i;
}

void FireAttack::calculate_time() {
	const double dt = Scene::DeltaTime();
	fire_interval_timer += dt;
	fire_add_timer += dt;
}

int32 FireAttack::get_have_firecharge() {
	return have_firecharge;
}

void FireAttack::firecharge_rotate(Vec2 direction) {
	if (fire_flag) {
		return;
	}
	firecharge_rotated = firecharge_texture->rotated(-Math::Pi*5/4 + direction.getAngle());
}



void FireAttack::firecharge_update() {
	Vec2 unit_dir = fire_temp_direction.withLength(1);
	double dt = Scene::DeltaTime();
	if (count_fire < 11 && count_fire >1 && SecondsF{ fire_add_timer } > 0.09s ) {
		firecharge_pos = fire_temp_pos + unit_dir * dt * fire_velocity * (count_fire - 1 + firepos_offset);
	}
}

Array<FireRectF> FireAttack::get_firerect() {
	return firerect;
}

void FireAttack::firerect_add(Vec2 pos) {
	firerect << FireRectF{ pos };
}
void FireAttack::firerect_remove() {
	firerect.remove_if([](FireRectF f) {return SecondsF{ f.get_timer() }>f.get_t(); });
}

void FireAttack::fire() {

	if (not fire_flag) {
		count_fire = 1;
		return;
	}
	double dt = Scene::DeltaTime();
	Vec2 unit_dir = fire_temp_direction.withLength(1);
	if (count_fire <= 10 && SecondsF{ fire_add_timer } > fire_add) {
		firerect_add(fire_temp_pos + unit_dir * dt * fire_velocity * (count_fire+firepos_offset));
		fire_add_timer = 0;
		count_fire++;
	}
	
}

Optional<Vec2> FireAttack::get_firecharge_pos() {
	if (firecharge_pos) {
		return firecharge_pos;
	}
	return none;
}

void FireAttack::fire_trigger(Vec2 pos,Vec2 direction) {
	if (have_firecharge <= 0) {
		return;
	}
	if (MouseR.down() && not fire_flag) {
		have_firecharge--;
		fire_flag = true;
		fire_interval_timer=0;
		fire_temp_pos = pos;
		fire_temp_direction = direction;
	}
	if (fire_flag && SecondsF{ fire_interval_timer }>fire_interval) {
		fire_flag = false;
	}
}

void FireAttack::update(Vec2 pos,Vec2 direction) {
	fire_trigger(pos, direction);
	firecharge_rotate(direction);
	fire();
	firerect_remove();
	firecharge_update();
	calculate_time();
	for (auto&& f : firerect) {
		f.update();
	}
	
}


void FireAttack::draw(){
	if (not (SecondsF{ fire_interval_timer }>fire_interval)&&firecharge_pos) {
		firecharge_rotated.drawAt(*firecharge_pos);
	}
	
	
}

void FireAttack::reset() {
	have_firecharge = 0;
	fire_add_timer = 0;
	fire_interval_timer = 0;
	firecharge_pos = none;
	firerect.clear();
	fire_flag = false;
}

SwordAttack::SwordAttack() {
	image = SWORD_TEXTURE.get();
	split_interval = area_theta / split;
	index_update = attack_interval / split;
}




void SwordAttack::sword_rotate() {
	image_rotated = image->rotated(-Math::Pi * 7 / 4 + *theta);
}
void SwordAttack::calculate_theta() {
	first_theta = temp_dir->getAngle() - area_theta / 2;
}

void SwordAttack::time_update() {
	double dt = Scene::DeltaTime();
	attack_interval_timer += dt;
	index_update_timer += dt;
}

void SwordAttack::index_change() {
	if (SecondsF{ index_update_timer } > index_update) {
		index_update_timer = 0;
		split_index++;
	}
}

void SwordAttack::index_reset() {
	split_index = 0;
}

void SwordAttack::attack_trigger(Vec2 dir) {
	if (not attack_flag && SecondsF{ attack_interval_timer } > attack_interval) {
		if (MouseL.down()) {
			attack_flag = true;
			attack_interval_timer = 0;
			temp_dir = dir;
		}
	}
	if (attack_flag && SecondsF{ attack_interval_timer } > attack_interval) {
		attack_flag = false;
		temp_dir = none;
		theta = none;
	}
}
Optional<Line> SwordAttack::get_line() {
	return attack_line;
}

void SwordAttack::line_update() {
	if ( temp_dir && split_index < split) {
		theta = first_theta + split_index * split_interval;
		attack_line = Line{ OffsetCircular{pos,double(offset),*theta},Arg::angle = *theta,length };
	}
	else {
		attack_line = none;
	}
}

void SwordAttack::update(Vec2 p, Vec2 dir) {
	pos = p;
	attack_trigger(dir);
	time_update();
	if (attack_flag) {
		calculate_theta();
		line_update();
		index_change();
		split_index = Min(split, split_index);
	}
	else {
		index_reset();
	}
}

void SwordAttack::draw() {
	if (attack_line) {
		if (temp_dir && theta) {
			sword_rotate();
			image_rotated.drawAt(attack_line->center());
		}
	}
}

void SwordAttack::reset() {
	attack_line = none;
	attack_interval_timer = 0;
	temp_dir = none;
	index_update_timer = 0;
	index_reset();
	theta = none;
}

AttackArea::AttackArea(FireAttack& f, SwordAttack& s) {
	for (auto&& firerect : f.get_firerect()) {
		fire_area << firerect.get_rect();
	}
	sword_area = s.get_line();
}

Optional<Line> AttackArea::get_sword_area() {
	return sword_area;
}
Array<RectF> AttackArea::get_fire_area() {
	return fire_area;
}

Player::Player(int32 initial_x, int32 initial_y,Msglog& m) :initial_pos(Vec2{ initial_x,initial_y }),msglog(m){
	pos = initial_pos;
	player_area = RectF{ Arg::center(pos),32 };
	arrow = ARROW_TEXTURE.get();
	FireAttack attack;
	current_image=PLAYER_FRONT_TEXTURE.get();
}

void Player::calculate_timer() {
	const double dt = Scene::DeltaTime();
	short_invisible_timer += dt;
}

RectF Player::get_player_area() {
	return player_area;
}

Array<Point> Player::get_fire_pos() {
	Array<Point> temp;
	for (auto&& f : fireattack.get_firerect()) {
		temp << Point{ int32(f.get_rect().centerX()),int32(f.get_rect().centerY()) };
	}
	return temp;
}

int32 Player::get_have_firecharge() {
	return fireattack.get_have_firecharge();
}

void Player::add_have_firecharge(int32 i) {
	fireattack.add_have_firecharge(i);
}

void Player::go_up() {
	if (KeyW.pressed()) {
		pos.y -= dt * velocity;
		if (current_image) {
			current_image->update();
		}
	}
}
void Player::go_down() {
	if (KeyS.pressed()) {
		pos.y += dt * velocity;
		if (current_image) {
			current_image->update();
		}
	}
}
void Player::go_left() {
	if (KeyA.pressed()) {
		pos.x -= dt * velocity;
		if (current_image) {
			current_image->update();
		}
	}
}
void Player::go_right() {
	if (KeyD.pressed()) {
		pos.x += dt * velocity;
		if (current_image) {
			current_image->update();
		}
	}
}
double Player::get_dtvel() {
	return dt * velocity;
}
void Player::calculate_cursordiff() {
	cursor_diff = Cursor::PosF() - pos;
}

void Player::cursor_draw() {
	arrow->rotated(cursor_diff.getAngle()).drawAt(OffsetCircular{ pos,double(cursor_r),cursor_diff.getAngle() });
}
void Player::add_maxhp(int32 i) {
	maxhp += i;
}
void Player::add_hp(int32 i) {
	hp += i;
}
void Player::add_power(int32 i) {
	power += i;
}
void Player::add_light(int32 i) {
	light += i;
}
void Player::add_score(int32 i) {
	score += i;
}
void Player::add_money(int32 i) {
	money += i;
}
void Player::set_money(int32 i) {
	money = i;
}
int32 Player::get_money() {
	return money;
}
int32 Player::get_score() {
	return score;
}
int32 Player::get_light() {
	return light;
}
int32 Player::get_power() {
	return power;
}
int32 Player::get_hp() {
	return hp;
}
int32 Player::get_maxhp() {
	return maxhp;
}

Vec2 Player::get_pos() {
	return pos;
}
Timer Player::get_dead_timer() {
	return dead_timer;
}
Seconds Player::get_dead_timer_ini() {
	return dead_timer_ini;
}
void Player::reset() {
	score = 0;
	maxhp = 5;
	hp = 4;
	power = 1;
	light = 0;
	knockback_flag = false;
	dead_timer.reset();
	money = 0;
	dt = 0;
	short_invisible_timer = 0;
	fireattack.reset();
	swordattack.reset();
	pos = initial_pos;
	player_area = RectF{ Arg::center(pos),32 };
	
}
void Player::start_dead_timer() {
	if (not dead_timer.isStarted()) {
		dead_timer.start();
	}
}
AttackArea Player::get_attack_area() {
	return AttackArea{ fireattack,swordattack };
}
bool Player::check_barrier(double dx, double dy,Array<Barrier>& barriers) {
	RectF d = player_area.movedBy(dx, dy);
	for (auto&& b : barriers) {
      if (d.intersects(b.get_area())) {
			return false;
		}
	}
	return true;
}

void Player::damaged(int32 i,Vec2 dir) {
	if (SecondsF{ short_invisible_timer } > short_invisible) {
		short_invisible_timer = 0;
		hp -= i;
		knockback_flag = true;
		knockback_dir = dir;
		if (hp > 0) {
			msglog.change_string(U"いたい");
		}
	}
	
	

}
void Player::knockback() {
	if (SecondsF{ short_invisible_timer } < knockback_time) {
		pos += knockback_dir.withLength(1) * knockback_velocity * Scene::DeltaTime();
		
	}
	else {
		knockback_flag = false;
	}
}
void Player::change_x(double x) {
	pos.x = x;
}
void Player::change_y(double y) {
	pos.y = y;
}
void Player::update_playerarea() {
	player_area.setPos(Arg::center(pos));
}
void Player::image_change() {
	double theta = cursor_diff.getAngle();
	if (theta >= -Math::Pi * 3 / 4 && theta < -Math::Pi / 4) {
		current_image = PLAYER_LEFT_TEXTURE.get();
	}
	else if (theta >= -Math::Pi / 4 && theta < Math::Pi / 4) {
		current_image = PLAYER_BACK_TEXTURE.get();
	}
	else if (theta >= Math::Pi / 4 && theta < Math::Pi * 3 / 4) {
		current_image = PLAYER_RIGHT_TEXTURE.get();
	}
	else {
		current_image = PLAYER_FRONT_TEXTURE.get();
	}
}

void Player::update(double d) {
	dt = d;
	knockback();
	short_invisible_timer += dt;
	player_area.setPos(Arg::center(pos));
	calculate_cursordiff();
	fireattack.update(pos, cursor_diff);
	swordattack.update(pos, cursor_diff);
	image_change();
}
void Player::draw(Rect maze) {
	if (current_image) {
		current_image->drawAt(pos, 2);
	}
	cursor_draw();
	for (auto&& f : fireattack.get_firerect()) {
		if (maze.contains(f.get_rect())) {
			f.draw();
		}
	}
	if (fireattack.get_firecharge_pos() && maze.contains(Circle{ *fireattack.get_firecharge_pos(),20 })) {
		fireattack.draw();
		
	}
	swordattack.draw();
	
}
