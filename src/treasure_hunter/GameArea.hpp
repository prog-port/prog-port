#pragma once
#include "Common.hpp"

class GameArea {
	Rect maze{ 0,0,750 };
	Rect gather{ 850,650,100 };
	Rect path{ Arg::bottomLeft(750,750),100,50 };
	Array<Rect> areas;
	Texture* path_image;
	TextureRegion path_image_flipped;
	const Texture* tile;
	const Texture* last_path;
public:
	GameArea();
	void draw_maze();
	void draw_gather_path();
	void draw_maze_frame();
	Rect get_maze();
	Rect get_gather();
	Rect get_path();
	Array<Rect> get_areas();
};
