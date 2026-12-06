#include <Siv3D.hpp>

const int32 WIDTH = 800;
const int32 HEIGHT = 600;

void setback() { //背景
	Scene::SetResizeMode(ResizeMode::Keep);
	Scene::SetBackground(Palette::Lightgreen);
	Scene::Resize(WIDTH, HEIGHT);
	Window::SetTitle(U"Boid simulator");
}

double length(Vec2 v) { //ベクトルの長さを返す関数
	return Math::Sqrt(Math::Pow(v.x, 2) + Math::Pow(v.y, 2));
}

enum struct MouseType : size_t {
	NoType,
	Bait,
	Predator
};

class Boid { //鳥１匹のクラス
	Triangle body; //三角形で描画する
	Vec2 pos; //鳥の中心座標
	Vec2 direction; //速度ベクトル
	double body_scale = 10; //描画三角形の大きさ
	Circle visible_area; //視界領域、rは半径
	double visible_r;
	Vec2 accel{ 0,0 }; //加速度ベクトル
	double separate_ratio;
	double alignment_ratio;
	double cohesion_ratio;
	double wall_potential;
	double mouse_ratio;
public:
	Boid(int32 area_size, int32 initial_velocity, double r, double& sr, double& ar, double& cr, double& wp, double& mr) :visible_r(r), separate_ratio(sr), alignment_ratio(ar), cohesion_ratio(cr), wall_potential(wp), mouse_ratio(mr) {
		pos = Vec2{ Random(0,area_size),Random(0,area_size) };
		direction = RandomVec2(initial_velocity);
		body = { pos,body_scale, direction.getAngle() };
		visible_area = { pos,visible_r };

	};
	void draw() {
		body = { pos,body_scale, direction.getAngle() };
		body.draw(Palette::Red, Palette::Blue, Palette::Blue);

	};
	void update(double& dt, double sup, double inf) {
		double dir_length = length(direction);
		direction = Circular{ Clamp(dir_length,inf,sup),direction.getAngle() };
		direction += accel * dt;
		pos += direction * dt;
		body = { pos,body_scale,direction.getAngle() };
		visible_area = { pos,visible_r };
		accel = Vec2{ 0,0 };
	};
	void setdir(Vec2 v) {
		direction = v;
	};
	Vec2 getdir() {
		return direction;
	};
	Vec2 getpos() {
		return pos;
	}
	void accelplus(Vec2 a) {
		accel += a;
	};
	void set_visible_r(double r) {
		visible_r = r;
	};
	double get_separate_ratio() {
		return separate_ratio;
	};
	double get_alignment_ratio() {
		return alignment_ratio;
	};
	double get_cohesion_ratio() {
		return cohesion_ratio;
	};
	double get_wall_potential() {
		return wall_potential;
	};
	double get_mouse_ratio() {
		return mouse_ratio;
	};
	void set_separate_ratio(double r) {
		separate_ratio = r;
	};
	void set_alignment_ratio(double r) {
		alignment_ratio = r;
	};
	void set_cohesion_ratio(double r) {
		cohesion_ratio = r;
	};
	void set_wall_potential(double r) {
		wall_potential = r;
	};
	void set_mouse_ratio(double r) {
		mouse_ratio = r;
	};
	double separation(Boid& other) { //分離する、距離の３乗に反比例した重みを加速度ベクトルに加算
		Vec2 diff = this->pos - other.pos;
		double diff_length = length(diff);
		if (0.00001 < diff_length && diff_length <= visible_r) {
			this->accel += diff * separate_ratio / (diff_length * diff_length);
		}
		return diff_length;
	};
	void alignment(Array<Boid*> others) { //整列、周辺の集団と同じ方向へ向かう
		Vec2 sum{ 0,0 };
		int32 n = others.size();
		if (n == 0) {
			return;
		}
		for (int32 i = 0; i < n; i++) {
			sum += others[i]->direction;
		}
		this->accel += (sum / n - this->direction) * this->alignment_ratio;
	};
	void cohesion(Array<Boid*> others) { //集合、周辺の集団の平均へ向かう
		Vec2 sum{ 0,0 };
		int32 n = others.size();
		if (n == 0) {
			return;
		}
		for (int32 i = 0; i < n; i++) {
			sum += others[i]->pos;
		}
		this->accel += (sum / n - this->pos) * this->cohesion_ratio;
	};
	void wall(int32 area_size) { //壁のポテンシャル
		const double margin = 100.0;


		if (pos.x < margin) {
			accel.x += EaseInQuint(Clamp(1 - pos.x / margin, 0.0, 1.0)) * wall_potential;
		}
		else if (pos.x > area_size - margin) {
			accel.x -= EaseInQuint(Clamp((pos.x - (area_size - margin)) / margin, 0.0, 1.0)) * wall_potential;
		}

		if (pos.y < margin) {
			accel.y += EaseInQuint(Clamp(1 - pos.y / margin, 0.0, 1.0)) * wall_potential;
		}
		else if (pos.y > area_size - margin) {
			accel.y -= EaseInQuint(Clamp((pos.y - (area_size - margin)) / margin, 0.0, 1.0)) * wall_potential;
		}
		pos.x = Clamp(pos.x, 0.1, double(area_size) - 0.1);
		pos.y = Clamp(pos.y, 0.1, double(area_size) - 0.1);
	};
	void vsMouse(MouseType& mt) { //マウスとの関係を加速度に加える
		if (mt == MouseType::NoType) {
			return;
		}
		else {
			Vec2 diff = Cursor::PosF() - pos;
			double diff_length = length(diff);
			if (diff_length > visible_r) {
				return;
			}
			if (mt == MouseType::Bait) {
				accel += diff * mouse_ratio;
			}
			else if (mt == MouseType::Predator) {
				accel -= diff * mouse_ratio;
			}
		}
	};
};



class Boids { //Boidをまとめるクラス。対象のエリアや速度の上限下限も決めておく
	Array<Boid> bs;
	Rect plotarea;
	double visible_r;
	double limitsup = 500;
	double limitinf = 100;
	int32 initial_vel;
	MouseType mousetype = MouseType::NoType;
public:
	Boids(int32 n, double r, double& sr, double& ar, double& cr, double& wp, double& mr, int32 initial_velocity = 100, int32 area_size = 500) :visible_r(r), initial_vel(initial_velocity) {
		plotarea = { 0,0,area_size };
		for (int i = 0; i < n; i++) {
			bs << Boid{ area_size,initial_velocity,visible_r ,sr,ar,cr,wp,mr };
		}
	};
	void reset() {
		int32 n = bs.size();
		double sr = bs[0].get_separate_ratio();
		double ar = bs[0].get_alignment_ratio();
		double cr = bs[0].get_cohesion_ratio();
		double wp = bs[0].get_wall_potential();
		double mr = bs[0].get_mouse_ratio();
		bs.clear();
		for (int32 i = 0; i < n; i++) {
			int32 area_size = plotarea.h;
			bs << Boid{ area_size,initial_vel,visible_r,sr,ar,cr,wp,mr };
		}
	};
	void change_n(int32 n) {
		int32 size = bs.size();
		if (size < n) {
			double sr = bs[0].get_separate_ratio();
			double ar = bs[0].get_alignment_ratio();
			double cr = bs[0].get_cohesion_ratio();
			double wp = bs[0].get_wall_potential();
			double mr = bs[0].get_mouse_ratio();
			for (int32 i = size; i < n; i++) {
				int32 area_size = plotarea.h;
				bs << Boid{ area_size,initial_vel,visible_r,sr,ar,cr,wp,mr };
			}
		}
		else if (size > n) {
			for (auto it = bs.begin() + n; it != bs.end();) {
				it = bs.erase(it);
			}
		}
	};
	void change_visible_r(double r) {
		visible_r = r;
		for (auto&& b : bs) {
			b.set_visible_r(r);
		}
	};
	void change_separate_ratio(double r) {
		for (auto&& b : bs) {
			b.set_separate_ratio(r);
		}
	};
	void change_alignment_ratio(double r) {
		for (auto&& b : bs) {
			b.set_alignment_ratio(r);
		}
	};
	void change_cohesion_ratio(double r) {
		for (auto&& b : bs) {
			b.set_cohesion_ratio(r);
		}
	};
	void change_wall_potential(double r) {
		for (auto&& b : bs) {
			b.set_wall_potential(r);
		}
	};
	void change_mousetype(MouseType mt) {
		mousetype = mt;
	};
	void change_mouse_ratio(double r) {
		for (auto&& b : bs) {
			b.set_mouse_ratio(r);
		}
	};
	MouseType get_mousetype() {
		return mousetype;
	};
	Rect get_plotarea() {
		return plotarea;
	};
	void draw() {
		plotarea.draw(Palette::White).drawFrame(2, Palette::Black);
		for (auto&& b : bs) {
			b.draw();
		}
	};
	void update(double& dt) {
		int32 n = bs.size();
		Array<Boid*> i_inner_area;
		for (int32 i = 0; i < n; i++) {
			for (int32 j = 0; j < n; j++) {
				if (j == i) {
					continue;
				}
				double diff_length = bs[i].separation(bs[j]);
				if (diff_length < visible_r) {
					i_inner_area << &bs[j];
				}
			}
			bs[i].alignment(i_inner_area);
			bs[i].cohesion(i_inner_area);
			if (plotarea.mouseOver()) {
				bs[i].vsMouse(mousetype);
			}
			bs[i].wall(plotarea.w);
			bs[i].update(dt, limitsup, limitinf);

			i_inner_area.clear();
		}
	}
};

void update(double& dt, Boids& bs) {
	const Transformer2D t{ Mat3x2::Translate(20,50) ,TransformCursor::Yes };
	bs.update(dt);
}

void draw(Boids& bs) {
	const Transformer2D t{ Mat3x2::Translate(20,50) ,TransformCursor::Yes };
	bs.draw();
	if (bs.get_mousetype() == MouseType::Predator && bs.get_plotarea().mouseOver()) {
		Circle{ Cursor::Pos(),10 }.draw(ColorF{ 1,0,0,0.2 });
	}
	else if (bs.get_mousetype() == MouseType::Bait && bs.get_plotarea().mouseOver()) {
		Circle{ Cursor::Pos(),10 }.draw(ColorF{ 0,0,1,0.2 });
	}
}

//パラメータ調節のためのGUIを用意
void parameter_gui(Boids& bs, double& boid_number, double& r, double& separate_ratio, double& alignment_ratio, double& cohesion_ratio, double& wall_potential, Array<String>& options, size_t& index, double& mouse_ratio) {
	const Transformer2D t{ Mat3x2::Translate(525,50) ,TransformCursor::Yes };
	if (SimpleGUI::Slider(U"N: {}"_fmt(int32(boid_number)), boid_number, 1, 200, Vec2{ 0,0 }, 150)) {
		bs.change_n(int32(boid_number));
	}
	if (SimpleGUI::Slider(U"視界半径: {:.2f}"_fmt(r), r, 0.1, 100, Vec2{ 0,50 }, 150)) {
		bs.change_visible_r(r);
	}
	if (SimpleGUI::Slider(U"分散度: {:.2f}"_fmt(separate_ratio), separate_ratio, 0.1, 5000, Vec2{ 0,100 }, 150)) {
		bs.change_separate_ratio(separate_ratio);
	}
	if (SimpleGUI::Slider(U"整列度: {:.2f}"_fmt(alignment_ratio), alignment_ratio, 0.01, 10, Vec2{ 0,150 }, 150)) {
		bs.change_alignment_ratio(alignment_ratio);
	}
	if (SimpleGUI::Slider(U"集合度: {:.2f}"_fmt(cohesion_ratio), cohesion_ratio, 0.01, 10, Vec2{ 0,200 }, 150)) {
		bs.change_cohesion_ratio(cohesion_ratio);
	}
	if (SimpleGUI::Slider(U"壁ポテ: {:.0f}"_fmt(wall_potential), wall_potential, 0, 10000, Vec2{ 0,250 }, 150)) {
		bs.change_wall_potential(wall_potential);
	}
	if (SimpleGUI::Slider(U"マウス: {:.2f}"_fmt(mouse_ratio), mouse_ratio, 0.01, 100, Vec2{ 0,300 }, 150)) {
		bs.change_mouse_ratio(mouse_ratio);
	}
	if (SimpleGUI::RadioButtons(index, options, Vec2{ 0,350 })) {
		bs.change_mousetype(static_cast<MouseType>(index));
	}
	if (SimpleGUI::Button(U"位置リセット", Vec2{ 120,350 }, 130)) {
		bs.reset();
	}
	if (SimpleGUI::Button(U"数値リセット", Vec2{ 120,400 }, 130)) {
		bs.change_separate_ratio(1500);
		bs.change_alignment_ratio(2.5);
		bs.change_cohesion_ratio(1);
		bs.change_wall_potential(1500);
		bs.change_mouse_ratio(15);
		bs.change_visible_r(45);
		bs.change_n(100);
		boid_number = 100;
		r = 45;
		separate_ratio = 1500;
		alignment_ratio = 2.5;
		cohesion_ratio = 1;
		wall_potential = 1500;
		mouse_ratio = 15;
	}
	//見やすいように三角形の向きとと速度ベクトルの関係を図示しておく
	Triangle triangle{ Vec2{150,480},50,Math::Pi / 2 };
	Line line{ (triangle.p1.x + triangle.p2.x) / 2 + 20,(triangle.p1.y + triangle.p2.y) / 2 ,triangle.p0.x + 20,triangle.p0.y };
	triangle.draw(Palette::Red, Palette::Blue, Palette::Blue);
	line.drawArrow(3, SizeF{ 10,10 }, Palette::Black);


}



void Main() {
	setback();
	double boid_number = 100;
	double r = 45;
	double separate_ratio = 1500;
	double alignment_ratio = 2.5;
	double cohesion_ratio = 1;
	double wall_potential = 1500;
	double mouse_ratio = 15;
	size_t index = 0;
	Array<String> options = {
		U"None",U"エサ",U"捕食者"
	};
	Boids bs{ int32(boid_number),r,separate_ratio,alignment_ratio,cohesion_ratio,wall_potential,mouse_ratio };
	while (System::Update()) {
		double dt = Scene::DeltaTime();
		parameter_gui(bs, boid_number, r, separate_ratio, alignment_ratio, cohesion_ratio, wall_potential, options, index, mouse_ratio);
		update(dt, bs);
		draw(bs);
	}
}
