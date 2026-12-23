#pragma once

#include "Object.hpp"
#include "Barrier.hpp"
#include "Treasure.hpp"
#include "Item.hpp"
#include "Enemy.hpp"
#include "GameStatus.hpp"

class GameArea;

class Objects {
    GameArea& gamearea;
	Player& player;
    Array<Barrier> bs;
	Array<Item> is;
	Array<Treasure> ts;
	Array <Slime> ss;
	SecondsF item_repop= 15s ;
	SecondsF treasure_repop= 10s ;
	SecondsF barrier_repop=5s;
	SecondsF slime_repop = 5s;
	Timer breaking_timer{ 0.2s };
	double item_repop_timer = 0;
	double treasure_repop_timer = 0;
	double barrier_repop_timer = 0;
	double slime_repop_timer = 0;
	Msglog& msglog;
	GameStatus& gamestatus;
public:
	Objects(GameArea& ga, Player& p,Msglog& m, GameStatus& gs);
	void damage_log(Barrier& b);
	void damage_log(Slime& s);
    void add_barrier();
	void calculate_timer();
    void remove_barrier(int32 i);
	void add_item();
	void remove_item(int32 i);
	void add_treasure();
	void remove_treasure(int32 i);
	void add_slime();
	void remove_slime(int32 i);
	void slime_notonbarriers();
    Array<Barrier> get_barriers();
	void reset();
	void update();
    void draw();
};
