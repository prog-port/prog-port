#include "Enemy.hpp"

Enemy::Enemy(GameArea& g,Player& p) :Object{ g } ,player(&p){
	maxhp = hp;
	score = 50;
}

void Enemy::touch() {
	if (player->get_player_area().intersects(area)) {
		player->damaged(1, to_player);
	}
}

String Enemy::get_break_string() {
	return break_string;
}
void Enemy::pos_to_pos_vec() {
	pos = Point{ int32(pos_vec.x),int32(pos_vec.y) };
}

void Enemy::calculate_dir() {
	to_player = player->get_pos() - pos;
	to_player = to_player.withLength(1);
}
void Enemy::calculate_time() {
	const double dt = Scene::DeltaTime();
	short_invisible_timer += dt;
	move_interval_timer += dt;
}
void Enemy::visiblearea_update() {
	visible_area = Circle{ pos,visible_r };
}
int32 Enemy::get_hp() {
	return hp;
}
int32 Enemy::get_maxhp() {
	return maxhp;
}
int32 Enemy::get_score() {
	return score;
}

void Enemy::sub_hp(int32 i) {
	if (SecondsF{ short_invisible_timer } > short_invisible) {
		hp -= i;
		short_invisible_timer = 0;
	}
	
}
void Enemy::notout() {
	if (not maze.intersects(area.top())) {
		pos_vec.y =0;
	}
	else if (not maze.intersects(area.bottom())) {
		pos_vec.y = maze.bottomY() - height;
	}
	if (not maze.intersects(area.left())) {
		pos_vec.x = 0;
	}
	else if (not maze.intersects(area.right())) {
		pos_vec.x = maze.rightX() - width;
	}
}
void Enemy::changepos(Vec2 v) {
	pos_vec = v;
}
Vec2 Enemy::get_posv() {
	return pos_vec;
}
Vec2 Enemy::get_dx() {
	return dx;
}
void Enemy::update() {
}
void Enemy::check_barrier(Array<Barrier>& barriers) {
	/*for (auto&& b : barriers) {
		if (b.get_area().intersects(area.movedBy(dx.x, dx.y))) {
			barrier_flag = true;
			return;
		}
	}
	barrier_flag = false;*/
}

void Enemy::barrier_avoid(Array<Barrier>& barriers) {
	for (auto&& b : barriers) {
		/*if (b.get_area().intersects(area)) {
			return;
		}
		else {*/
			if ((dx.x>0&&b.get_area().intersects(area.movedBy(dx.x, 0).right()))|| (dx.x<0&&b.get_area().intersects(area.movedBy(dx.x, 0).left()))) {
				dx.x = 0;
			}
			if ((dx.y<0&&b.get_area().intersects(area.movedBy(0,dx.y).top()))||( dx.y>0&&b.get_area().intersects(area.movedBy(0, dx.y).bottom())) ){
				dx.y = 0;
			}
			if (b.get_area().intersects(area.movedBy(randomwalk.x, randomwalk.y))) {
				randomwalk = Vec2{ 0,0 };
			}
		//}
	}
}


bool Enemy::get_delete_flag() {
	return delete_flag;
}

Slime::Slime(GameArea& g, Player& p,int32 phase) :Enemy{ g,p } {
	velocity = 50;
	hp = Random(phase, phase * 3);
	size = Random(1.0, double(phase));
	color = static_cast<EnemyColor>(Random(0, Min(phase, 6)));
	switch (color) {
	case EnemyColor::Red:
        image.set_gif(*SLIME_RED_GIF);
		break;
	case EnemyColor::Orange:
     image.set_gif(*SLIME_ORANGE_GIF);
		break;
	case EnemyColor::Yellow:
     image.set_gif(*SLIME_YELLOW_GIF);
		break;
	case EnemyColor::Green:
      image.set_gif(*SLIME_GREEN_GIF);
		break;
	case EnemyColor::Cyan:
       image.set_gif(*SLIME_CYAN_GIF);
		break;
	case EnemyColor::Blue:
       image.set_gif(*SLIME_BLUE_GIF);
		break;
	case EnemyColor::Purple:
       image.set_gif(*SLIME_PURPLE_GIF);
		break;
	}
	width = 30*size;
	height = 24*size;
	breaking=0.2s;
	do {
		pos = Point{ Random(g.get_maze().leftX() + width, g.get_maze().rightX() - width),Random(g.get_maze().topY() + height,g.get_maze().bottomY() - height) };
		set_width_height(width, height);
	} while (area.intersects(player->get_player_area()));
	maxhp = hp;
	visible_r = 200*size;
	pos_vec = pos;
	score = 10*static_cast<int32>(color)+10;
	string = U"スライム";
	break_string = U"スライムを倒した {}点獲得"_fmt(score);
}

void Slime::attack() {
	
}



void Slime::move(Array<Barrier>& barriers) {
	set_width_height(width, height);
	const double dt = Scene::DeltaTime();
	

	
	//check_barrier(barriers);
	
	if (player->get_pos().intersects(visible_area)) {
		if (maze.contains(area.movedBy(dx.x, dx.y))) {
			dx = to_player * dt * velocity;
			barrier_avoid(barriers);
			pos_vec += dx;
		}
	}
	else {
		
		if (move_interval_timer > move_interval.count()) {
			randomwalk=RandomVec2(velocity)*dt;
			barrier_avoid(barriers);
			move_interval_timer = 0;
		}
		pos_vec += randomwalk;
	}
	
}

void Slime::start_knockback() {
	knockback = -to_player.withLength(knockback_length);
	temp = pos_vec;
	target = pos_vec + *knockback;
}

void Slime::knockback_update() {
	if (SecondsF{ short_invisible_timer } >= short_invisible ) {
		knockback = none;
	}
	if (knockback) {
		pos_vec = temp.lerp(target, EaseOutExpo(short_invisible_timer / short_invisible.count()));
	}
}




void Slime::update(Array<Barrier>& barriers) {
	set_width_height(width, height);
	pos_to_pos_vec();
	visiblearea_update();
	knockback_update();
	calculate_dir();
	calculate_time();
	touch();
	attack();
	move(barriers);
    image.update();
	notout();
	if (hp <= 0) {
		broke_flag = true;
	}
	if (broke_flag&&knockback) {
		if (SecondsF{ breaking_timer } > breaking) {
			delete_flag = true;
		}
		else {
			breaking_timer += Scene::DeltaTime();
		}
	}
	

}

void Slime::draw() {
	if (SecondsF{ short_invisible_timer } < short_invisible && not broke_flag && not spawn_flag) {
		double p = short_invisible_timer*4/ (short_invisible.count());
		while (p > 1) {
			p -= 1;
		}
		ColorF color{ 1,1,1,p };
		const ScopedColorMul2D colorMul{ color };
      image.draw(pos,size);
	}
	else if (spawn_flag) {
		if (SecondsF{ short_invisible_timer } > short_invisible) {
			spawn_flag = false;
		}
	}
	else if (broke_flag) {
		double p = 1- 2*short_invisible_timer  / (short_invisible.count());
		while (p > 1) {
			p -= 1;
		}
		ColorF color{ p,p,p,p };
		const ScopedColorMul2D colorMul{ color };
     image.draw(pos, size);
	}
	else {
     image.draw(pos, size);
	}
}
