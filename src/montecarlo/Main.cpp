# include <Siv3D.hpp> // Siv3D v0.6.16

const int32 WIDTH = 800;
const int32 HEIGHT = 600;

void setback() { //背景の設定
	Scene::SetResizeMode(ResizeMode::Keep);
	Scene::SetBackground(Palette::Lightgreen);
	Scene::Resize(WIDTH, HEIGHT);
	Window::SetTitle(U"Montecarlo simulator");
}

class PlotArea { //プロット描画のエリア
	Rect r;
	Circle c;
	int32 length = 400;
public:
	PlotArea() {
		r = { 0,0,length };
		c = { 0,length,length };
	};
	void draw() {
		r.draw(Palette::White);
		c.drawPie(0, Math::Pi / 2, ColorF{ 1.0,0,0,0.5 });
	};
	void drawframe() {
		r.drawFrame(0, 2, Palette::Black);
	};
	bool isincircle(Vec2 pos) {
		if (Math::Sqrt(Math::Pow(400 - pos.y, 2) + Math::Pow(pos.x, 2)) <= 400) {
			return true;
		}
		return false;
	};
	int32 getlength() {
		return length;
	};
};

class Particle { //プロットする点、プロットエリアを受け取る
	Vec2 pos;
	Circle c;
	bool incircle;
public:
	Particle(PlotArea& pa) {
		pos = Vec2{ Random(0,pa.getlength()),Random(0,pa.getlength()) };
		c = { pos,2 };
		incircle = pa.isincircle(pos);
	};
	void draw() {
		if (incircle) {
			c.draw(Palette::Blue);
		}
		else {
			c.draw(Palette::Cornflowerblue);
		}
	};
	bool getincircle() {
		return incircle;
	};
};

class Particles { //座標の集合と、そこから確率計算
	Array<Particle> ps;
	int32 count;
	double count_smoothdamp = 0;
	double countall_smoothdamp = 0;
	double p_smoothdamp = 0;
public:
	Particles(int32 n, PlotArea& pa) :count(0) {
		for (int32 i = 0; i < n; i++) {
			Particle temp{ pa };
			ps << temp;
			if (temp.getincircle()) {
				count++;
			}
		}
	};
	void add(int32 n, PlotArea& pa) {
		for (int32 i = 0; i < n; i++) {
			Particle temp{ pa };
			ps << temp;
			if (temp.getincircle()) {
				count++;
			}
		}
	};
	double calculate() {
		if (ps.size() == 0) {
			return -1;
		}
		return double(count) / double(ps.size());
	};
	double smoothdamp_calculate(double& velocity) {
		double target = calculate();
		p_smoothdamp = Math::SmoothDamp(p_smoothdamp, target, velocity, 0.2);
		return p_smoothdamp;
	}
	void draw(const Font& f, double& velocity_p, double& velocity_c, double& velocity_a) {
		for (auto&& p : ps) {
			p.draw();
		}
		RoundRect{ 430,180,300,140,10 }.draw(Palette::White);

		RoundRect{ 0,410,400,130,10 }.draw(Palette::White).drawFrame(5, Palette::Black);
		f(U"エリア上{:>8}"_fmt(smoothdamp_count(velocity_c))).draw(32, Vec2{ 450,200 }, Palette::Black);
		f(U"全体　　{:>8}"_fmt(smoothdamp_countall(velocity_a))).draw(32, Vec2{ 450,250 }, Palette::Black);

		double value = calculate();
		if (value == -1) {
			f(U"何もありません").draw(50, 450, Palette::Black);

		}
		else {
			f(U"π ~ {:.7f}"_fmt(smoothdamp_calculate(velocity_p) * 4)).draw(20, 420, Palette::Black);

		}
		f(U"      (π = {:.7f})"_fmt(Math::Pi)).draw(30, 15, 490, Palette::Black);

	};
	void reset() {
		ps.clear();
		count = 0;
		count_smoothdamp = 0;
		p_smoothdamp = 0;
		countall_smoothdamp = 0;
	};
	int32 smoothdamp_count(double& velocity) {
		count_smoothdamp = Math::SmoothDamp(count_smoothdamp, count, velocity, 0.2);
		return count_smoothdamp;
	};
	int32 smoothdamp_countall(double& velocity) {
		countall_smoothdamp = Math::SmoothDamp(countall_smoothdamp, ps.size(), velocity, 0.2);
		return countall_smoothdamp;
	};

};

void draw(PlotArea& pa, Particles& ps, const Font& f, double& velocity_p, double& velocity_c, double& velocity_a) { //描画関数
	const Transformer2D t{ Mat3x2::Translate(50,50) };
	pa.draw();
	ps.draw(f, velocity_p, velocity_c, velocity_a);
	pa.drawframe();
}

void update(PlotArea& pa, Particles& ps, double& v) { //ユーザーの操作を受け取る
	SimpleGUI::Slider(U"{:.0f}"_fmt(v), v, 1, 10000, Vec2{ 500,150 }, 60, 200);
	if (SimpleGUI::Button(U"リセット", Vec2{ 500,50 }, 100)) {
		ps.reset();
	}
	if (SimpleGUI::Button(U"追加", Vec2{ 500,100 }, 100)) {
		ps.add(v, pa);
	}

}

void showfps(const Font& f) {
	f(U"FPS: {}"_fmt(Profiler::FPS())).draw(20, Vec2{ 650, 50 }, Palette::Black);
}


void Main() {
	setback();
	PlotArea pa;
	Particles ps{ 10,pa };
	double v = 1;
	double velocity_p = 0;
	double velocity_c = 0;
	double velocity_a = 0;
	const Font f(FontMethod::MSDF, 48, Typeface::Bold);
	const Font f_fps(FontMethod::MSDF, 48);
	while (System::Update()) {
		draw(pa, ps, f, velocity_p, velocity_c, velocity_a);
		update(pa, ps, v);
		showfps(f_fps);
	}
}
