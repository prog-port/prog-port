#include "VisibleArea.hpp"
#include "VisibleArea.hpp"
#include "GameArea.hpp"
#include "Player.hpp"
#include "Objects.hpp"

VisibleArea::VisibleArea(GameArea& ga, Player& p, Objects& objs,Msglog& m): gamearea(ga), player(p), objects(objs),msglog(m) {
    maze = gamearea.get_maze();
	tree = TREE_TEXTURE.get();
	torch = ANIMATED_TORCH_TEXTURE.get();
	ground = GROUND_TEXTURE.get();
	visible_r = initial_visible_r;
	visible_r_blur = visible_r / 5;
	torch_visible_r_blur = torch_visible_r*2 / 5;
	all_area[0]<< Rect{ light.leftX() + visible_r_blur,light.topY(),light.w - 2 * visible_r_blur,visible_r_blur };
	all_area[0]<< Rect{ light.leftX(),light.topY() + visible_r_blur,light.w,light.h - 2 * visible_r_blur };
	all_area[0]<< Rect{ light.leftX() + visible_r_blur,light.bottomY() - visible_r_blur,light.w - 2 * visible_r_blur,visible_r_blur };
}

void VisibleArea::add_have_torch(int32 i){
	have_torch += i;
}

void VisibleArea::set_torch() {
	if (have_torch > 0 && KeySpace.down() && maze.contains(player.get_player_area())) {
		add_have_torch(-1);
		msglog.change_string(U"現在地にたいまつを置きました");
		int32 x = int32(player.get_pos().x);
		int32 y = int32(player.get_pos().y);
		all_area[1] << Rect{ x - torch_visible_r + torch_visible_r_blur,y - torch_visible_r,(torch_visible_r -torch_visible_r_blur)*2,torch_visible_r_blur };
		all_area[1] << Rect{ x - torch_visible_r,y - torch_visible_r + torch_visible_r_blur,torch_visible_r * 2,(torch_visible_r - torch_visible_r_blur) * 2 };
		all_area[1] << Rect{ x - torch_visible_r + torch_visible_r_blur ,y + torch_visible_r-torch_visible_r_blur,(torch_visible_r - torch_visible_r_blur) * 2,torch_visible_r_blur };
	}
}

void VisibleArea::fire_visible() {
	Array<Point> points = player.get_fire_pos();
	if (points.size() > all_area[2].size()/3 ) {
		for (int32 i = 0; i < points.size(); i++) {
			int32 x = points[i].x;
			int32 y = points[i].y;
			all_area[2] << Rect{ x - torch_visible_r + torch_visible_r_blur,y - torch_visible_r,(torch_visible_r - torch_visible_r_blur) * 2,torch_visible_r_blur };
			all_area[2] << Rect{ x - torch_visible_r,y - torch_visible_r + torch_visible_r_blur,torch_visible_r * 2,(torch_visible_r - torch_visible_r_blur) * 2 };
			all_area[2] << Rect{ x - torch_visible_r + torch_visible_r_blur ,y + torch_visible_r - torch_visible_r_blur,(torch_visible_r - torch_visible_r_blur) * 2,torch_visible_r_blur };
			
		}
	}
	else {
		while (points.size()!=all_area[2].size()/3) {
			all_area[2].pop_front();
			all_area[2].pop_front();
			all_area[2].pop_front();
		}
	}
}

int32 VisibleArea:: get_have_torch() {
	return have_torch;
}

void VisibleArea::reset() {
	have_torch = 10;
	all_area[0] = { Rect{0,0,0,0},Rect{0,0,0,0} ,Rect{0,0,0,0} };
	all_area[1].clear();
	all_area[2].clear();
	initial_visible_r = 100;
	visible_r = initial_visible_r;
}

void VisibleArea::update() {
	int32 goal = initial_visible_r + r_interval * player.get_light();
	if (goal != visible_r) {
		if (flag) {
			flag = false;
		}
		else {
			flag = true;
			visible_r++;
			visible_r_blur = visible_r /5;
		}
	}
	set_torch();
	fire_visible();
	light = Rect{ Arg::center(Cursor::Pos()), visible_r };
	torch->update();
	all_area[0][0] = Rect{light.leftX() + visible_r_blur,light.topY(),light.w - 2 * visible_r_blur,visible_r_blur};
	all_area[0][1]=Rect{ light.leftX(),light.topY() + visible_r_blur,light.w,light.h - 2 * visible_r_blur };
	all_area[0][2] = Rect{ light.leftX() + visible_r_blur,light.bottomY() - visible_r_blur,light.w - 2 * visible_r_blur,visible_r_blur };
}



void VisibleArea::draw(int32 offset_x,int32 offset_y,bool state_isplaying) const {
    gamearea.draw_gather_path();
	if (gamearea.get_gather().intersects(player.get_player_area()) || gamearea.get_path().intersects(player.get_player_area())) {
		if (state_isplaying) {
			player.draw(maze);
		}
	}
	
    {
        const ScopedRenderStates2D sampler{ SamplerState::RepeatLinear };
        tree->mapped(gamearea.get_maze().size).draw();
    }
    {
		if (all_area[0].isEmpty()) {
			return;
		}
		for (int32 i = 0; i < all_area.size(); i++) {
			for (int32 j = 0; j < all_area[i].size(); j++) {
				Graphics2D::SetScissorRect(all_area[i][j].movedBy(offset_x, offset_y));

				RasterizerState rs = RasterizerState::Default2D;
				rs.scissorEnable = true;
				const ScopedRenderStates2D rasterizer{ rs };
				const ScopedRenderStates2D sampler{ SamplerState::RepeatLinear };
				ground->mapped(gamearea.get_maze().size).draw();

					if (gamearea.get_maze().intersects(player.get_player_area()) || gamearea.get_gather().intersects(player.get_player_area()) || gamearea.get_path().intersects(player.get_player_area())) {
						player.draw(maze);
					}

					objects.draw();
			}
		}if (state_isplaying) {
			for (int32 i = 1; i < all_area[1].size(); i += 3) {
				torch->drawAt(all_area[1][i].center());
			}
		}
		gamearea.draw_maze_frame();
    }
}
