#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

struct Point
{
	int x;
	int y;
};

void gotoxy(int x, int y)
{
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

class Shape
{
	string type;

public:
	Shape();
	Shape(string t);
	virtual ~Shape();

	string GetType() const;

	virtual void Print() const = 0;
	virtual void Save(ofstream& out) const = 0;
};

class Line : public Shape
{
	Point p1;
	Point p2;

public:
	Line();
	Line(Point start, Point end);
	~Line();

	void Print() const override;
	void Save(ofstream& out) const override;
};

class RectangleShape : public Shape
{
	Point topLeft;
	int width;
	int height;

public:
	RectangleShape();
	RectangleShape(Point tl, int w, int h);
	~RectangleShape();

	void Print() const override;
	void Save(ofstream& out) const override;
};

class PolylineShape : public Shape
{
	Point* points;
	int count;

public:
	PolylineShape();
	PolylineShape(const Point* pts, int cnt);
	PolylineShape(const PolylineShape& other);
	PolylineShape& operator=(const PolylineShape& other);
	~PolylineShape();

	void Print() const override;
	void Save(ofstream& out) const override;
};

void DrawSegment(Point a, Point b, char symbol = '*')
{
	int dx = abs(b.x - a.x);
	int dy = abs(b.y - a.y);
	int steps = (dx > dy) ? dx : dy;

	if (steps == 0)
	{
		gotoxy(a.x, a.y);
		cout << symbol;
		return;
	}

	double xInc = (b.x - a.x) / (double)steps;
	double yInc = (b.y - a.y) / (double)steps;

	double x = a.x;
	double y = a.y;

	for (int i = 0; i <= steps; i++)
	{
		gotoxy((int)round(x), (int)round(y));
		cout << symbol;
		x += xInc;
		y += yInc;
	}
}


Shape::Shape() : type("Unknown") {}

Shape::Shape(string t) : type(t) {}

Shape::~Shape() {}

string Shape::GetType() const { return type; }


Line::Line() : Shape("Line"), p1{ 0, 0 }, p2{ 0, 0 } {}

Line::Line(Point start, Point end) : Shape("Line"), p1(start), p2(end) {}

Line::~Line() {}

void Line::Print() const
{
	DrawSegment(p1, p2, '*');
}

void Line::Save(ofstream& out) const
{
	out << GetType() << " " << p1.x << " " << p1.y << " " << p2.x << " " << p2.y << endl;
}


RectangleShape::RectangleShape() : Shape("Rectangle"), topLeft{ 0, 0 }, width(0), height(0) {}

RectangleShape::RectangleShape(Point tl, int w, int h) : Shape("Rectangle"), topLeft(tl), width(w), height(h) {}

RectangleShape::~RectangleShape() {}

void RectangleShape::Print() const
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (i == 0 || i == height - 1 || j == 0 || j == width - 1)
			{
				gotoxy(topLeft.x + j, topLeft.y + i);
				cout << '*';
			}
		}
	}
}

void RectangleShape::Save(ofstream& out) const
{
	out << GetType() << " " << topLeft.x << " " << topLeft.y << " " << width << " " << height << endl;
}


PolylineShape::PolylineShape() : Shape("Polyline"), points(nullptr), count(0) {}

PolylineShape::PolylineShape(const Point* pts, int cnt) : Shape("Polyline"), count(cnt)
{
	if (count > 0 && pts != nullptr)
	{
		points = new Point[count];
		for (int i = 0; i < count; i++)
		{
			points[i] = pts[i];
		}
	}
	else
	{
		points = nullptr;
		count = 0;
	}
}

PolylineShape::PolylineShape(const PolylineShape& other) : Shape(other.GetType()), count(other.count)
{
	if (count > 0)
	{
		points = new Point[count];
		for (int i = 0; i < count; i++)
		{
			points[i] = other.points[i];
		}
	}
	else
	{
		points = nullptr;
	}
}

PolylineShape& PolylineShape::operator=(const PolylineShape& other)
{
	if (this == &other) return *this;

	delete[] points;
	count = other.count;
	if (count > 0)
	{
		points = new Point[count];
		for (int i = 0; i < count; i++)
		{
			points[i] = other.points[i];
		}
	}
	else
	{
		points = nullptr;
	}
	return *this;
}

PolylineShape::~PolylineShape()
{
	delete[] points;
}

void PolylineShape::Print() const
{
	if (count < 1 || points == nullptr) return;

	if (count == 1)
	{
		gotoxy(points[0].x, points[0].y);
		cout << '*';
		return;
	}

	for (int i = 0; i < count - 1; i++)
	{
		DrawSegment(points[i], points[i + 1], '*');
	}
}

void PolylineShape::Save(ofstream& out) const
{
	out << GetType() << " " << count;
	for (int i = 0; i < count; i++)
	{
		out << " " << points[i].x << " " << points[i].y;
	}
	out << endl;
}


int main()
{
	Point polyPts[6] = { { 25, 5 }, { 35, 3 }, { 30, 7 }, { 40, 7 }, { 50, 1 }, { 60, 5 } };

	Shape* shapes[3];
	shapes[0] = new Line({ 2, 2 }, { 15, 8 });
	shapes[1] = new RectangleShape({ 2, 11 }, 14, 6);
	shapes[2] = new PolylineShape(polyPts, 6);

	for (int i = 0; i < 3; i++)
	{
		shapes[i]->Print();
	}

	ofstream file("shapes.txt");
	if (file.is_open())
	{
		for (int i = 0; i < 3; i++)
		{
			shapes[i]->Save(file);
		}
		file.close();
	}

	gotoxy(0, 20);
	cout << "Shapes saved to shapes.txt" << endl;

	for (int i = 0; i < 3; i++)
	{
		delete shapes[i];
	}
}
