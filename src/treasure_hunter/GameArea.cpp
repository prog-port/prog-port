#include "GameArea.hpp"
GameArea::GameArea() {
	areas << maze;
	areas << gather;
	areas << path;
	path_image = PATH_TEXTURE.get();
	path_image_flipped = path_image->flipped();
	tile = TILE_TEXTURE.get();
	last_path = LAST_PATH_TEXTURE.get();
}


void GameArea::draw_maze() {
	maze.draw(Palette::Blue);
}
void GameArea::draw_gather_path() {
	
	for (int32 i = 0; i < path.w ; i+= path_image->width()) {
		path_image->draw(Point{ path.leftX() + i,path.topY() });
		path_image_flipped.draw(Point{ path.leftX()+i ,path.topY()+path_image->height()});
	}
	const ScopedRenderStates2D sampler{ SamplerState::RepeatLinear };
	tile->mapped(gather.size).draw(gather.tl());
	last_path->draw(gather.leftCenter());
	path.top().draw(2,Palette::Black);
	path.bottom().draw(2,Palette::Black);
	gather.top().draw(2, Palette::Black);
	gather.bottom().draw(2, Palette::Black);
	gather.right().draw(2, Palette::Black);
	Line{gather.tl(),gather.topCenter()}.draw(2, Palette::Black);
}
void GameArea::draw_maze_frame() {
	maze.top().draw(2, Palette::Black);
	maze.bottom().draw(2, Palette::Black);
	maze.left().draw(2, Palette::Black);
	Line{ maze.tr(),Point{maze.rightX(),path.topY()}}.draw(2, Palette::Black);
}
Rect GameArea::get_maze() {
	return maze;
}
Rect GameArea::get_gather() {
	return gather;
}
Rect GameArea::get_path() {
	return path;
}

Array<Rect> GameArea::get_areas() {
	return areas;
}
