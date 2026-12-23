#pragma once
#include "Player.hpp"
#include "GameArea.hpp"
#include "GameStatus.hpp"
#include "VisibleArea.hpp"
#include "Objects.hpp"
#include "UI.hpp"
#include "Shop.hpp"

enum class State {
	Title,
	Start,
	Playing,
	End,
	Result
};

class Game {
	Player& player;
	GameArea& gamearea;
	VisibleArea& visiblearea;
	GameStatus& gamestatus;
	Objects& objects;
	Msglog& msglog;
	Shop& shop;
	MoneyExchange& moneyexchange;
	Timer curtain_timer{ 3s};
	double curtain_time = 3;
	const Font* font;
	const Font* font_bold;
	const Texture* light;
	const Texture* plus_power;
	const Texture* firecharge;
	const Texture* torch;
	Texture* curtain;
	Texture* curtain_bottom;
	TextureRegion curtain_mir;
	TextureRegion curtain_bottom_mir;
	double count_velocity = 500;
	double current_show;
	bool pause = false;
	State state = State::Title;
	Optional<RectF> curtain_area;
	Optional<RectF> curtain_bottom_area=none;
	Optional<RectF> start_button;
	Optional<RectF> end_button;
	Optional<RectF> retry_button;
	double scrolling_velocity = 200;
	Optional<RectF> phase_draw_area;
	RoundRect information_background{ 760,0,200,630 ,10 };
	Grid<Rect> hide_rects;
	Array<Rect> hide_timebar;
	Timer score_drawing{ 1s };
	Optional<int32> final_score=none;
	Optional<int32> final_phase=none;
	Timer score_calculate{ 0.5s };
public:
	Game(Player& p,GameArea& ga,VisibleArea& va,GameStatus& gs,Objects& os,Msglog& mlog,Shop& s,MoneyExchange& me);
	void player_move();
	void player_notout();
	bool get_pause();
	void show_score(int32 offset_x, int32 offset_y);
	void show_hp(int32 offset_x,int32 offset_y);
	void show_light(int32 offset_x, int32 offset_y);
	void show_power(int32 offset_x, int32 offset_y);
	void show_money(int32 offset_x, int32 offset_y);
	void show_torch(int32 offset_x, int32 offset_y);
	void show_firecharge(int32 offset_x, int32 offset_y);
	void pause_update();
	void pause_draw();
	void playing_to_end();
	void start_update();
	void curtain_draw();
	void title_update();
	void title_draw();
	void end_update();
	void reset();
	void result_update();
	void result_draw();
	void hide_information();
	void hide_time();
	void phase_update();
	void phase_draw();
	void update(double& dt);
	void draw(int32 offset_x,int32 offset_y);
};



void transforme_update_draw(Game& g, double& dt);


