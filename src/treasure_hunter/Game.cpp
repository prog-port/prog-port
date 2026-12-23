#include "Game.hpp"


Game::Game(Player& p, GameArea& ga, VisibleArea& va, GameStatus& gs, Objects& os,Msglog& mlog, Shop& s, MoneyExchange& me) :player(p), gamearea(ga), visiblearea(va), gamestatus(gs), objects(os),msglog(mlog) ,moneyexchange(me),shop(s){
	current_show = player.get_score();
	light = LIGHT_TEXTURE.get();
	plus_power = PLUS_POWER_TEXTURE.get();
	font = FONT.get();
	font_bold = FONT_BOLD.get();
	firecharge = FIRE_CHARGE_TEXTURE.get();
	torch = TORCH_TEXTURE.get();
	curtain = CURTAIN_TEXTURE.get();
	curtain_bottom = CURTAIN_BOTTOM_TEXTURE.get();
	curtain_mir = curtain->mirrored();
	curtain_bottom_mir = curtain_bottom->mirrored();
	curtain_area = gamearea.get_maze();
	start_button = RectF{ Arg::center(gamearea.get_maze().centerX(),gamearea.get_maze().centerY()),150,50};
	end_button = RectF{ Arg::center(gamearea.get_maze().centerX(),gamearea.get_maze().centerY() + 100),150,50 };
	int32 hiderect_r = 10;
	hide_rects.resize( information_background.h / hiderect_r,information_background.w / hiderect_r);
	int32 offset_x = information_background.x;
	int32 offset_y = information_background.y;
	for (int32 i = 0; i < hide_rects.width(); i++) {
		for (int32 j = 0; j < hide_rects.height(); j++) {
			hide_rects[j][i] = Rect{ j*hiderect_r,i*hiderect_r,hiderect_r }.movedBy(offset_x, offset_y);
		}
	}
	offset_x = gamestatus.get_timebar().x;
	offset_y = gamestatus.get_timebar().y;
	for (int32 i = 0; i < gamestatus.get_timebar().w/hiderect_r; i++) {
		hide_timebar << Rect{ i * hiderect_r,0,hiderect_r }.movedBy(offset_x, offset_y);
	}
}

void check_barrier() {

}

void Game::player_move() {
	Rect maze = gamearea.get_maze();
	Rect path = gamearea.get_path().stretched(50, 0);
	Rect gather = gamearea.get_gather();
	RectF player_area = player.get_player_area();
	double delta = player.get_dtvel();
	Array<Barrier> barriers=objects.get_barriers();
	if (maze.contains(RectF{ player_area.x + delta,player_area.y,player_area.w,player_area.h }) || path.contains(RectF{ player_area.x + delta,player_area.y,player_area.w,player_area.h }) || gather.contains(RectF{ player_area.x + delta,player_area.y,player_area.w,player_area.h })) {
		if (player.check_barrier(delta, 0,barriers)) {
			player.go_right();
		}
	}
	if (maze.contains(RectF{ player_area.x - delta,player_area.y,player_area.w,player_area.h }) || path.contains(RectF{ player_area.x - delta,player_area.y,player_area.w,player_area.h }) || gather.contains(RectF{ player_area.x - delta,player_area.y,player_area.w,player_area.h })) {
		if (player.check_barrier(-delta, 0,barriers)) {
			player.go_left();
		}
	}
	if (maze.contains(RectF{ player_area.x,player_area.y + delta,player_area.w,player_area.h }) || path.contains(RectF{ player_area.x,player_area.y + delta,player_area.w,player_area.h }) || gather.contains(RectF{ player_area.x,player_area.y + delta,player_area.w,player_area.h })) {
		if (player.check_barrier(0, delta,barriers)) {
			player.go_down();
		}
	}
	if (maze.contains(RectF{ player_area.x,player_area.y - delta,player_area.w,player_area.h }) || path.contains(RectF{ player_area.x,player_area.y - delta,player_area.w,player_area.h }) || gather.contains(RectF{ player_area.x,player_area.y - delta,player_area.w,player_area.h })) {
		if (player.check_barrier(0, -delta,barriers)) {
			player.go_up();
		}
	}
	/*
	if (player_area.x + player_area.w < maze.w) {
		player.go_right();
	}
	if (player_area.x> 0) {
		player.go_left();
	}
	if (player_area.y + player_area.h < maze.h) {
		player.go_down();
		if (player_area.y > path.y) {
			if (player_area.x + player_area.w < path.rightX()) {
				player.go_right();
				player.go_left();
			}
		}
	}
	if (player_area.y  > 0) {
		player.go_up();
	}
	*/
}

void Game::player_notout() {
	Rect maze = gamearea.get_maze();
	Rect path = gamearea.get_path().stretched(50, 0);
	Rect gather = gamearea.get_gather();
	RectF player_area = player.get_player_area();
	if (maze.topY() <= player_area.topY() && player_area.topY() < gather.topY()) {
		if (maze.leftX() <= player_area.leftX() && player_area.rightX() <= maze.rightX()) {
			return;
		}
	}
	else if (path.topY() <= player_area.topY() && player_area.bottomY() <= maze.bottomY()) {
		if (maze.leftX() <= player_area.leftX() && player_area.rightX() <= gather.rightX()) {
			return;
		}
	}
	else if (gather.topY() <= player_area.topY() && player_area.topY() < path.topY()) {
		if ((maze.leftX() <= player_area.leftX() && player_area.rightX() <= maze.rightX()) || (gather.leftX() <= player_area.leftX() && player_area.rightX() <= gather.rightX()) ){
			return;
		}
	}
	player.change_x(Clamp(player.get_pos().x, gamearea.get_maze().leftCenter().x + player.get_player_area().w, gamearea.get_maze().rightX() - player.get_player_area().w));
	player.change_y(Clamp(player.get_pos().y, gamearea.get_maze().topCenter().y + player.get_player_area().h, gamearea.get_maze().bottomY() - player.get_player_area().h));
	player.update_playerarea();
}

void Game::show_score(int32 offset_x, int32 offset_y) {
	int32 target_score = player.get_score();
	const double dt = Scene::DeltaTime();
	current_show += int32(dt * count_velocity);
	if (current_show > target_score) {
		current_show = target_score;
	}
	
	(*font)(U"{:>5}"_fmt(current_show)).draw(60, offset_x, offset_y, Palette::Blue);
}

void Game::show_hp(int32 offset_x,int32 offset_y) {
	int32 hp_bar = 180;
	int32 n = player.get_maxhp();
	int32 hp = player.get_hp();
	int32 one_width = hp_bar / n;
	for (int32 i = 0; i < n; i++) {
		if (i < hp) {
			Rect{ offset_x + one_width * i,offset_y,one_width,30 }.draw(Palette::Red).drawFrame(3,Palette::Black);
		}
		else {
			Rect{ offset_x + one_width * i,offset_y,one_width,30 }.draw(Palette::Black).drawFrame(3, Palette::Black);
		}
	}
	(*font)(U"HP: {} / {}"_fmt(hp , n)).draw(30, Arg::bottomLeft(offset_x, offset_y), Palette::Blue);
}

void Game::show_light(int32 offset_x, int32 offset_y) {
	int32 num = player.get_light();
	for (int32 i = 0; i < num; i++) {
		if (i >= 10) {
			break;
		}
		Rect frame{ offset_x + (i % 5) * 32,offset_y + (i / 5) * 32 ,32 };
		light->fitted(frame.size).drawAt(frame.center());
		frame.drawFrame(2, Palette::Black);
	}
	if (num > 10) {
		(*font_bold)(U"+{}"_fmt(num - 10)).draw(30, offset_x + 130, offset_y + 50, Palette::Blue);
	}
}
void Game::show_power(int32 offset_x, int32 offset_y) {
	int32 num = player.get_power() - 1;
	for (int32 i = 0; i < num; i++) {
		if (i >= 10) {
			break;
		}
		Rect frame{ offset_x + (i % 5) * 32,offset_y + (i / 5) * 32 ,32};
		plus_power->fitted(frame.size).drawAt(frame.center());
		frame.drawFrame(2, Palette::Black);
	}
	if (num > 10) {
		(*font_bold)(U"+{}"_fmt(num - 10)).draw(30, offset_x + 130, offset_y + 50, Palette::Blue);
	}
}

void Game::show_money(int32 offset_x, int32 offset_y) {
	(*font)(U"money: {:>5}"_fmt(player.get_money())).draw(30, offset_x, offset_y, Palette::Blue);
}

void Game::show_torch(int32 offset_x, int32 offset_y) {
	int32 num = visiblearea.get_have_torch();
	for (int32 i = 0; i < num; i++) {
		if (i >= 10) {
			break;
		}
		Rect frame{ offset_x + (i % 5) * 32,offset_y + (i / 5) * 32 ,32 };
		torch->fitted(frame.size).drawAt(frame.center());
		frame.drawFrame(2, Palette::Black);
	}
	if (num > 10) {
		(*font_bold)(U"+{}"_fmt(num-10)).draw(30, offset_x + 130, offset_y + 50, Palette::Blue);
	}
}

void Game::show_firecharge(int32 offset_x, int32 offset_y) {
	int32 num = player.get_have_firecharge();
	for (int32 i = 0; i < num; i++) {
		if (i >= 10) {
			break;
		}
		Rect frame{ offset_x + (i % 5) * 32,offset_y + (i / 5) * 32 ,32 };
		firecharge->fitted(frame.size).drawAt(frame.center());
		frame.drawFrame(2, Palette::Black);
	}
	if (num > 10) {
		(*font_bold)(U"+{}"_fmt(num-10)).draw(30, offset_x + 130, offset_y + 50, Palette::Blue);
	}
}

void Game::pause_update() {
	if (KeyP.down()) {
		pause = not pause;
	}
	
}

void Game::pause_draw() {
	(*font)(U"PAUSE").drawAt(50, 400, 400);
}

bool Game::get_pause() {
	return pause;
}

void Game::playing_to_end() {
	if (player.get_hp() <= 0 || gamestatus.get_deadline_flag()) {
		state = State::End;
	}
}
void Game::hide_information() {
	int32 N=0;
	if (state == State::Playing) {
		return;
	}
	else if (state == State::Title || state == State::Result) {
		N = hide_rects.height() * hide_rects.width();
	}
	else if(state==State::Start){
		N = curtain_timer.progress1_0() * hide_rects.height() * hide_rects.width();
	}
	else if (state == State::End) {
		N = curtain_timer.progress0_1() * hide_rects.height() * hide_rects.width();
	}
	int32 count = 0;
	for (int32 i = 0; i < hide_rects.width(); i++) {
		for (int32 j = 0; j < hide_rects.height(); j++) {
			if (i == 0 && j == 0) {
				hide_rects[j][i].rounded(10, 0, 0, 0).draw(Palette::White);
			}
			else if (i == 0 && j == hide_rects.height() - 1) {
				hide_rects[j][i].rounded(0, 10, 0, 0).draw(Palette::White);
			}
			else if (i == hide_rects.width()-1 && j == 0) {
				hide_rects[j][i].rounded(0, 0, 0, 10).draw(Palette::White);
			}
			else if (i == hide_rects.width()-1 && j == hide_rects.height() - 1) {
				hide_rects[j][i].rounded(0, 0, 10, 0).draw(Palette::White);
			}
			else {
				hide_rects[j][i].draw(Palette::White);
			}
			count++;
			if (count > N) {
				return;
			}
		}
	}
}
void Game::hide_time() {
	int32 N = 0;
	if (state == State::Playing) {
		return;
	}
	else if (state == State::Title || state == State::Result) {
		N = hide_timebar.size();
	}
	else if (state == State::Start) {
		N = curtain_timer.progress1_0() * hide_timebar.size();
	}
	else if (state == State::End) {
		N = curtain_timer.progress0_1() * hide_timebar.size();;
	}
	for (int32 i = 0; i<hide_timebar.size(); i++) {
		hide_timebar[i].draw(Palette::White);
		if (i > N) {
			return;
		}
	}
}
void Game::start_update() {
	if (state == State::Start) {
		curtain_area = RectF{ gamearea.get_maze().tl(),gamearea.get_maze().w, gamearea.get_maze().h * curtain_timer.sF() / curtain_time- curtain_bottom->height() };
		curtain_bottom_area = RectF{ curtain_area->bl(),curtain_area->w,curtain_bottom->height() };
		if (curtain_timer.reachedZero()) {
			state = State::Playing;
			curtain_timer.reset();
			curtain_area = none;
			curtain_bottom_area = none;
		}
	}
}
void Game::curtain_draw() {
	if (curtain_area) {
		if (state == State::Title || state == State::Result) {
			if (curtain_area->h < gamearea.get_maze().h) {
				curtain_area->h = gamearea.get_maze().h;
			}
			for (int32 i = 0; i < curtain_area->w; i += curtain->width()) {
				for (int32 j = 0; j < curtain_area->h; j += curtain->height()) {
					if (i % 2 == 0) {
						curtain->draw(i, j);
					}
					else {
						curtain_mir.draw(i, j);
					}
				}
			}
		}

		if (state == State::Start || state == State::End) {
			for (int32 i = 0; i < curtain_area->w; i += curtain->width()) {
				for (int32 j = 0; j < (curtain_area->h + curtain_bottom_area->h); j += curtain->height()) {
					if (j < curtain_area->h) {
						if (i % 2 == 0) {
							curtain->draw(i, j);
						}
						else {
							curtain_mir.draw(i, j);
						}
					}
					else {
						if (i % 2 == 0) {
							curtain_bottom->draw(i, j);
						}
						else {
							curtain_bottom_mir.draw(i, j);
						}
					}
				}
			}

			if (state == State::Start) {
				(*font_bold)(curtain_timer.s() + 1).drawAt(80, gamearea.get_maze().center(), Palette::White);
			}
			if (state == State::End) {
				(*font_bold)(U"GAMEOVER").drawAt( 80, Vec2{ gamearea.get_maze().centerX(),Min(gamearea.get_maze().centerY(),curtain_area->centerY()) }, Palette::White);
			}

		}
	}
}


void Game::title_update() {
	if (state == State::Title) {
		if (not curtain_area) {
			curtain_area = gamearea.get_maze();
		}
		if (not start_button) {
			start_button = RectF{ Arg::center( gamearea.get_maze().centerX(),gamearea.get_maze().centerY()),150,50 };
		}
		if (not end_button) {
			end_button = RectF{ Arg::center(gamearea.get_maze().centerX(),gamearea.get_maze().centerY() + 100),150,50 };
		}
		if (start_button->leftClicked()) {
			state = State::Start;
			curtain_timer.start();
			start_button = none;
			end_button = none;
			curtain_bottom_area = RectF{ curtain_area->bl(),curtain_bottom->width(),curtain_bottom->height() };
			return;
		}
		if (end_button->leftClicked()) {
			//System::Exit();
			msglog.change_string(U"Web版では終了しません。\nwindows版ではウィンドウが閉じます。");
			return;
		}
	}
}

void Game::title_draw() {
	if (state == State::Title) {
		if (start_button && end_button) {
			if (start_button->mouseOver()) {
				start_button->draw(Palette::Gray).drawFrame(2, Palette::Black);
				end_button->draw(Palette::White).drawFrame(2, Palette::Black);
			}
			else if (end_button->mouseOver()) {
				start_button->draw(Palette::White).drawFrame(2, Palette::Black);
				end_button->draw(Palette::Gray).drawFrame(2, Palette::Black);
			}
			else {
				start_button->draw(Palette::White).drawFrame(2, Palette::Black);
				end_button->draw(Palette::White).drawFrame(2, Palette::Black);
			}
			(*font_bold)(TITLE).drawAt(80, Vec2{ gamearea.get_maze().centerX(),gamearea.get_maze().centerY() - 100 }, Palette::White);
			(*font)(U"スタート").drawAt(30, start_button->center(), Palette::Black);
			(*font)(U"終了").drawAt(30, end_button->center(), Palette::Black);
		}
		
	}
}

void Game::end_update() {
	if (state == State::Playing) {
		if (player.get_hp() <= 0) {
			msglog.change_string(U"体力が0になりました");
			state = State::End;
		}
		else if (gamestatus.get_deadline_flag()) {
			msglog.change_string(U"タイムアップ");
			state = State::End;
		}
	}
	if (state == State::End) {
		curtain_timer.start();
		curtain_area = RectF{ gamearea.get_maze().tl(),gamearea.get_maze().w, gamearea.get_maze().h *(1- curtain_timer.sF() / curtain_time) - curtain_bottom->height() };
		curtain_bottom_area = RectF{ curtain_area->bl(),curtain_area->w,curtain_bottom->height() };
		if (curtain_timer.reachedZero()) {
			state = State::Result;
			curtain_timer.reset();
		}
	}
}

void Game::result_update() {
	if (state == State::Result) {
		if (not curtain_area) {
			curtain_area = gamearea.get_maze();
		}
		if (not retry_button) {
			retry_button = RectF{ Arg::center(gamearea.get_maze().centerX(),gamearea.get_maze().centerY()),150,50 };
		}
		if (not end_button) {
			end_button = RectF{ Arg::center(gamearea.get_maze().centerX(),gamearea.get_maze().centerY() + 100),150,50 };
		}
		if (retry_button->leftClicked()) {
			state = State::Start;
			reset();
			curtain_timer.start();
			retry_button = none;
			end_button = none;
			curtain_bottom_area = RectF{ curtain_area->bl(),curtain_bottom->width(),curtain_bottom->height() };
			return;
		}
		if (end_button->leftClicked()) {
			//System::Exit();
			msglog.change_string(U"Web版では終了しません。\nwindows版ではウィンドウが閉じます。");
			return;
		}
	}
}

void Game::result_draw() {
	if (state == State::Result) {
		score_drawing.start();
		if (not final_score && not final_phase) {
			final_score = player.get_score();
			final_phase = gamestatus.get_phase();
		}
		if (score_drawing.reachedZero()) {
			score_calculate.start();
			if (score_calculate.reachedZero() && final_phase > 0) {
				*final_score += 500;
				*final_phase -= 1;
				score_calculate.restart();
			}
		}
		if (retry_button && end_button) {
			if (retry_button->mouseOver()) {
				retry_button->draw(Palette::Gray).drawFrame(2, Palette::Black);
				end_button->draw(Palette::White).drawFrame(2, Palette::Black);
			}
			else if (end_button->mouseOver()) {
				retry_button->draw(Palette::White).drawFrame(2, Palette::Black);
				end_button->draw(Palette::Gray).drawFrame(2, Palette::Black);
			}
			else {
				retry_button->draw(Palette::White).drawFrame(2, Palette::Black);
				end_button->draw(Palette::White).drawFrame(2, Palette::Black);
			}
			(*font)(U"リトライ").drawAt(30, retry_button->center(), Palette::Black);
			(*font)(U"終了").drawAt(30, end_button->center(), Palette::Black);
			(*font_bold)(U"score: {}"_fmt(*final_score)).drawAt( 80, retry_button->centerX(), retry_button->centerY() - 200, Palette::White);
			if (final_phase != 0) {
				(*font_bold)(U"+ phase {:<2} x 500"_fmt(*final_phase)).drawAt( 80, retry_button->centerX(), retry_button->centerY() - 100, Palette::White);
			}
		}
		
	}
}
void Game::reset() {
	player.reset();
	visiblearea.reset();
	gamestatus.reset();
	objects.reset();
	msglog.change_string(U"");
	state = State::Start;
	final_score = none;
	final_phase = none;
	score_drawing.reset();
	score_calculate.reset();
}

void Game::phase_update() {
	if (state != State::Playing) {
		phase_draw_area = none;
		return;
	}
	if (gamestatus.get_phase_changed() && not phase_draw_area) {
		phase_draw_area = RectF{ Arg::leftCenter(gamearea.get_maze().rightCenter()),500,100 };
		phase_draw_area->moveBy(-0.01, 0);
	}
	else if (phase_draw_area) {
		phase_draw_area->moveBy(-scrolling_velocity * Scene::DeltaTime(),0);
	}
	if (phase_draw_area && not gamearea.get_maze().intersects(*phase_draw_area)) {
		phase_draw_area = none;
	}
}

void Game::phase_draw() {
	if (phase_draw_area) {
		Graphics2D::SetScissorRect(gamearea.get_maze().movedBy(25,25));
		RasterizerState rs = RasterizerState::Default2D;
		rs.scissorEnable = true;
		const ScopedRenderStates2D rasterizer{ rs };
		(*font_bold)(U"PHASE {:<2}"_fmt(gamestatus.get_phase())).drawAt(80,phase_draw_area->center(), Palette::Black);
	}
}



void Game::update(double& dt) {
	title_update();
	start_update();
	end_update();
	result_update();
	msglog.update();
	
	phase_update();
	if (state == State::Playing) {
		pause_update();
		if (not pause) {
			player_move();
			player.update(dt);
			gamestatus.update();
			visiblearea.update();
			objects.update();
			shop.update();
			moneyexchange.update();
			player_notout();
			
		}
	}
}

void Game::draw(int32 offset_x, int32 offset_y) {
	bool isplaying = (state == State::Playing || state==State::End) ? true : false;
	visiblearea.draw(offset_x, offset_y,isplaying);
	phase_draw();
	curtain_draw();
	title_draw();
	gamestatus.draw();
	result_draw();
	information_background.draw( ColorF{1,1,1,0.6} );
	show_score(770, 0);
	show_hp(770, 120);
	show_money(770, 150);
	show_power(770, 200);
	show_light(770, 300);
	show_torch(770, 400);
	show_firecharge(770, 500);
	msglog.draw();
	shop.draw();
	moneyexchange.draw();
	
	if (pause) {
		pause_draw();
	}
	hide_information();
	hide_time();
	
}


void transforme_update_draw(Game& g, double& dt) {
	{
		Texture* brick = BRICK_TEXTURE.get();
		const ScopedColorMul2D colorMul{ ColorF{2,2,2,0.5} };
		
		const ScopedRenderStates2D sampler{ SamplerState::RepeatLinear };
		brick->mapped(WIDTH, HEIGHT).draw();
	}
	int32 offset_x = 25;
	int32 offset_y = 25;
	const Transformer2D t{ Mat3x2::Translate(offset_x,offset_y),TransformCursor::Yes };
	g.draw(offset_x,offset_y);
	g.update(dt);
	
}

