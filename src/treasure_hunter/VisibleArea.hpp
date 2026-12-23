#pragma once
#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "GameArea.hpp"
#include "Player.hpp"
#include "Objects.hpp"



class VisibleArea {
    Rect maze;
    Rect light{ 0,0 ,0 };
    int32 visible_r;
	int32 visible_r_blur;
	int32 r_interval = 30;
	bool flag = true;
	int32 initial_visible_r = 100;
	const Texture* tree=nullptr;
	GIFPlayer* torch = nullptr;
    GameArea& gamearea;
    Player& player;
    Objects& objects;
	Array<Array<Rect>> all_area = { {},{},{} };
	int32 have_torch=10;
	int32 torch_visible_r = 50;
	int32 torch_visible_r_blur;
	Msglog& msglog;
	const Texture* ground;
	
public:
    VisibleArea(GameArea& ga, Player& p, Objects& objs,Msglog& m);
	void add_have_torch(int32 i);
	void set_torch();
	int32 get_have_torch();
	void fire_visible();
	void reset();
    void update();
    void draw(int32 offset_x,int32 offset_y, bool state_isplaying) const;
};
