#include "Object.hpp"

Object::Object(GameArea& gamearea) :maze(gamearea.get_maze()) {
	pos = Point{ Random(maze.leftX(),maze.rightX()),Random(maze.topY(),maze.bottomY()) };
}
Object::Object(GameArea& gamearea,int32 i):maze(gamearea.get_maze()),width(i) {
	pos = Point{ Random(maze.leftX(),maze.rightX()-width),Random(maze.topY(),maze.bottomY()-width) };
	area = Rect{ pos,width };
}


void Object::set_width_height(int32 w,int32 h) {
	area = Rect{ pos,w,h };
}


Rect Object::get_area() {
	return area;
}

String Object::get_string() {
	return string;
}





