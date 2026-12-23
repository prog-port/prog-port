#pragma once


#include "GameArea.hpp"
#include "UI.hpp"



enum class ObjType {
	Barrier,
	Enemy,
	Item,
	Treasure,
};

class Object {
protected:
	Point pos;
	int32 width=0;
	Rect area;
	Rect maze;
	String string;
public:
	Object(GameArea& gamearea);
	Object(GameArea& gamearea,int32 i);
	virtual ~Object() = default;
	void set_width_height(int32 w,int32 h);
	virtual void draw()=0;
	Rect get_area();
	String get_string();
	virtual void update() = 0;
};





