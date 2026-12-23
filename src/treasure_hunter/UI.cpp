#include "UI.hpp"


ObjectHPBar::ObjectHPBar(Point offset):tl(offset) {
	bar = Rect{ tl,width,height };
}

void ObjectHPBar::change_hpbar(int32 max,int32 cur) {
	maxhp = max;
	hp=cur;
	one_width = width / *maxhp;
}

void ObjectHPBar::delete_hpbar() {
	break_timer.start();
	if ((maxhp && hp) && break_timer.reachedZero()) {
		maxhp = none;
		hp = none;
		break_timer.reset();
	}
}

void ObjectHPBar::update() {
	
	if (hp&&*hp<=0) {
		*hp = 0;	
	}
	delete_hpbar();
}

void ObjectHPBar::draw(const Font* font) {
	if (maxhp && hp) {
		for (int32 i = 0; i < maxhp; i++) {
			if (i < hp) {
				Rect{ tl.x + one_width * i,tl.y,one_width,30 }.draw(Palette::Red).drawFrame(3, Palette::Black);
			}
			else {
				Rect{ tl.x + one_width * i,tl.y,one_width,30 }.draw(Palette::Black).drawFrame(3, Palette::Black);
			}
		}
		(*font)(U"HP: {} / {}"_fmt(*hp, *maxhp)).draw(30, Arg::bottomLeft(tl.x+width+50, tl.y+height+10), Palette::Black);
	}
}

Msglog::Msglog() {
	font = FONT.get();
}

void Msglog::change_string(String s) {
	hpbar.delete_hpbar();
	target_string = s;
	change_flag = true;
}

void Msglog::set_hpbar(int32 max, int32 hp) {
	hpbar.change_hpbar(max, hp);
}

void Msglog::add_string(String s) {
	target_string += s;
}

void Msglog::delete_string(String s) {
	int32 size_target = target_string.size();
	int32 size_s = s.size();
	if (size_target < size_s) {
		return;
	}
	String temp;
	for (int32 i = 0; i < size_s; i++) {
		temp += target_string[i];
	}
	for (auto itr = target_string.begin() + size_s; itr != target_string.end(); itr++) {
		if (temp == s) {
			target_string.erase(itr - size_s, itr );
			return;
		}
		else {
			temp.pop_front();
			temp.insert(temp.end(), *itr);
		}
	}
	
}


void Msglog::delete_col() {
	for (auto itr = target_string.begin(); itr!=target_string.end(); itr++) {
		if (*itr == U'\n') {
			target_string.erase(itr + 1, target_string.end());
			return;
		}
	}
}

void Msglog::delete_hpbar() {
	hpbar.delete_hpbar();
}
String Msglog::get_string() {
	return target_string;
}

void Msglog::update() {
	const double dt = Scene::DeltaTime();
	hpbar.update();
	current_string.clear();
	if (change_flag) {
		output_N = 0;
		change_flag = false;
	}
	
	output_N += dt * velocity;
	if (output_N > target_string.size()) {
		output_N = target_string.size();
	}
	
	for (int i = 0; i < int(output_N); i++) {
		current_string += target_string[i];
	}
}

void Msglog::draw() {
	box.draw(ColorF{1,1,1,0.8}).drawFrame(0,2, Palette::Black);
	(*font)(current_string).draw(32,box, Palette::Black);
	hpbar.draw(font);
}

