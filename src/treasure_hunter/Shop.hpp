#pragma once
#include "Player.hpp"
#include "GameStatus.hpp"
#include "UI.hpp"
#include "VisibleArea.hpp"

enum class ShopItemIndex {
	TimeExtender,
	Torch,
	FireCharge,
	RiceBall
};

class MoneyExchange {
	Rect area;
	Player& player;
	String string;
	String exchanging;
	String nomoney;
	Optional<Rect> button;
	Msglog& msglog;
	const Font* font;
	bool exchanging_flag=false;
	bool change_string_flag = false;
	double exchange_velocity = 300;
	double smoothdamp_velocity = 0;
	const Texture* sealing_red;
public:
	MoneyExchange(GameArea& ga, Player& p,Msglog& ml);
	bool player_isin();
	void check_button_clicked();
	void pop_button(int32 offset_x,int32 offset_y);
	void update();
	void draw();
};

//使ったときの判定、購入は後



class ShopItem {
protected:
	const Texture* image;
	String string;
	String name;
	Msglog& msglog;
	int32 price;
public:
	ShopItem(Msglog& m);
	virtual ~ShopItem() = default;
	virtual void effect()=0;
	const Texture* get_image() const;
	const String get_string() const;
	const int32 get_price() const;
};

class TimeExtender:public ShopItem {
	Seconds time;
	GameStatus& gamestatus;
public:
	TimeExtender(GameStatus& g, Msglog& m);
	void effect() override;
};


class Torch:public ShopItem {
	int32 purchase;
	VisibleArea& visiblearea;
public:
	Torch(VisibleArea& va, Msglog& m);
	void effect() override;
};

class FireCharge:public ShopItem {
	int32 purchase;
	Player& player;
public:
	FireCharge(Msglog& m,Player& p);
	void effect() override;
};

class RiceBall:public ShopItem {
	Player& player;
public:
	RiceBall(Player& p, Msglog& m);
	void effect() override;
};


class Shop {
	TimeExtender timeextender;
	Torch torch;
	FireCharge firecharge;
	RiceBall riceball;
	Rect area;
	Player& player;
	String string;
	String nomoney;
	String buy;
	Optional<Rect> button_time;
	Optional<Rect> button_torch;
	Optional<Rect> button_firecharge;
	Optional<Rect> button_riceball;
	Msglog& msglog;
	const Font* font;
	bool buy_flag = false;
	bool change_string_flag = false;
	bool add_string_flag = false;
	double exchange_velocity = 300;
	double smoothdamp_velocity = 0;
	const Texture* sealing_blue;
public:
	Shop(GameArea& g, Msglog& m, Player& p, VisibleArea& v, GameStatus& gs);
	bool player_isin();
	void pop_button_time(int32 offset_x, int32 offset_y);
	void pop_button_torch(int32 offset_x, int32 offset_y);
	void pop_button_firecharge(int32 offset_x, int32 offset_y);
	void pop_button_riceball(int32 offset_x, int32 offset_y);
	void buy_item(ShopItemIndex type);
	void button_time_mouse();
	void button_torch_mouse();
	void button_firecharge_mouse();
	void button_riceball_mouse();
	void button_arrangement(int32 offset_x, int32 offset_y);
	void change_add_flag();
	void update();
	void draw();
};


