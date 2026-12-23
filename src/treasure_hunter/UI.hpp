#pragma once
#include "Common.hpp"



class ObjectHPBar {
	Optional<int32> maxhp=none;
	Optional<int32> hp=none;
	int32 velocity=500;
	int32 width=400;
	int32 height=30;
	int32 one_width;
	Point tl;
	Rect bar;
	Timer break_timer{ 1s };
public:
	ObjectHPBar(Point offset);
	void change_hpbar(int32 max, int32 cur);
	void delete_hpbar();
	void update();
	void draw(const Font* font);
};
class Msglog {
	ObjectHPBar hpbar{ Point{10,810} };
	const Font* font;
	Rect box{ 0,760,950,100 };
	String target_string;
	String current_string;
	bool change_flag = false;
	bool add_flag = false;
	double velocity=100;
	double output_N=0;
public:
	Msglog() ;
	void change_string(String s);
	void set_hpbar(int32 max, int32 hp);
	void delete_hpbar();
	void add_string(String s);
	void delete_string(String s);
	void delete_col();
	String get_string();
	void update();
	void draw();
};


