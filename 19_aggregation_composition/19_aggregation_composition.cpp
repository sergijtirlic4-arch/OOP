#include <iostream>
using namespace std;

class Engine
{
	double volume;
	int horsePower;
	string fuelType;

public:
	Engine();
	Engine(double vol, int hp, string fuel);
	void Show() const;
};

class Body
{
	string type;
	string color;

public:
	Body();
	Body(string t, string c);
	void Show() const;
};

class Wheels
{
	int count;
	int radius;
	string season;

public:
	Wheels();
	Wheels(int cnt, int rad, string seas);
	void Show() const;
};

class Doors
{
	int count;
	bool isElectricWindow;

public:
	Doors();
	Doors(int cnt, bool elec);
	void Show() const;
};

class Transmission
{
	string type;
	int gearsCount;

public:
	Transmission();
	Transmission(string t, int gears);
	void Show() const;
};

class Headlights
{
	string lampType;
	bool isAuto;

public:
	Headlights();
	Headlights(string lamp, bool autoLight);
	void Show() const;
};


class Driver
{
	string name;
	string surname;
	int age;
	int experience;

public:
	Driver();
	Driver(string n, string s, int a, int exp);
	void Show() const;
};


class Car
{
	string brand;
	string model;
	int year;

	Engine engine;
	Body body;
	Wheels wheels;
	Doors doors;
	Transmission transmission;
	Headlights headlights;

	Driver* driver;

public:
	Car();
	Car(string br, string mod, int y, Engine eng, Body b, Wheels wh, Doors dr, Transmission tr, Headlights hl);
	Car(string br, string mod, int y, Engine eng, Body b, Wheels wh, Doors dr, Transmission tr, Headlights hl, Driver* drv);

	void AddDriver(Driver* drv);
	void Show() const;
};

Engine::Engine() : volume(1.6), horsePower(110), fuelType("Petrol") {}
Engine::Engine(double vol, int hp, string fuel) : volume(vol), horsePower(hp), fuelType(fuel) {}
void Engine::Show() const
{
	cout << "Engine: " << volume << "L, " << horsePower << " HP, Fuel: " << fuelType << endl;
}

Body::Body() : type("Sedan"), color("White") {}
Body::Body(string t, string c) : type(t), color(c) {}
void Body::Show() const
{
	cout << "Body: " << type << ", Color: " << color << endl;
}

Wheels::Wheels() : count(4), radius(16), season("All-season") {}
Wheels::Wheels(int cnt, int rad, string seas) : count(cnt), radius(rad), season(seas) {}
void Wheels::Show() const
{
	cout << "Wheels: " << count << " pcs, R" << radius << ", Season: " << season << endl;
}

Doors::Doors() : count(4), isElectricWindow(true) {}
Doors::Doors(int cnt, bool elec) : count(cnt), isElectricWindow(elec) {}
void Doors::Show() const
{
	cout << "Doors: " << count << ", Electric windows: " << (isElectricWindow ? "Yes" : "No") << endl;
}

Transmission::Transmission() : type("Manual"), gearsCount(5) {}
Transmission::Transmission(string t, int gears) : type(t), gearsCount(gears) {}
void Transmission::Show() const
{
	cout << "Transmission: " << type << " (" << gearsCount << " gears)" << endl;
}

Headlights::Headlights() : lampType("Halogen"), isAuto(false) {}
Headlights::Headlights(string lamp, bool autoLight) : lampType(lamp), isAuto(autoLight) {}
void Headlights::Show() const
{
	cout << "Headlights: " << lampType << ", Auto-light: " << (isAuto ? "Yes" : "No") << endl;
}

Driver::Driver() : name("No name"), surname("No surname"), age(18), experience(0) {}
Driver::Driver(string n, string s, int a, int exp) : name(n), surname(s), age(a), experience(exp) {}
void Driver::Show() const
{
	cout << "Driver: " << name << " " << surname
		<< ", Age: " << age << ", Experience: " << experience << " years" << endl;
}

Car::Car() : brand("Unknown"), model("Unknown"), year(2020), driver(nullptr) {}

Car::Car(string br, string mod, int y,
	Engine eng, Body b, Wheels wh, Doors dr, Transmission tr, Headlights hl)
	: brand(br), model(mod), year(y),
	engine(eng), body(b), wheels(wh), doors(dr), transmission(tr), headlights(hl),
	driver(nullptr)
{
}

Car::Car(string br, string mod, int y,
	Engine eng, Body b, Wheels wh, Doors dr, Transmission tr, Headlights hl,
	Driver* drv)
	: brand(br), model(mod), year(y),
	engine(eng), body(b), wheels(wh), doors(dr), transmission(tr), headlights(hl),
	driver(drv)
{
}

void Car::AddDriver(Driver* drv)
{
	driver = drv;
}

void Car::Show() const
{
	cout << "========================================" << endl;
	cout << "CAR: " << brand << " " << model << " (" << year << ")" << endl;
	cout << "----------------------------------------" << endl;
	engine.Show();
	body.Show();
	wheels.Show();
	doors.Show();
	transmission.Show();
	headlights.Show();
	cout << "----------------------------------------" << endl;

	if (driver != nullptr)
	{
		driver->Show();
	}
	else
	{
		cout << "Driver: No driver assigned to this car." << endl;
	}
	cout << "========================================" << endl << endl;
}

int main()
{
	Driver driver1("Olexandr", "Kovalenko", 32, 10);

	Car car1(
		"Toyota", "Camry", 2022,
		Engine(2.5, 203, "Petrol"),
		Body("Sedan", "Black"),
		Wheels(4, 18, "Summer"),
		Doors(4, true),
		Transmission("Automatic", 8),
		Headlights("LED", true)
	);

	car1.Show();

	car1.AddDriver(&driver1);

	car1.Show();

	Driver driver2("Iryna", "Melnyk", 28, 6);
	Car car2(
		"BMW", "X5", 2023,
		Engine(3.0, 286, "Diesel"),
		Body("SUV", "Dark Blue"),
		Wheels(4, 20, "All-season"),
		Doors(5, true),
		Transmission("Automatic", 8),
		Headlights("Laser", true),
		&driver2
	);

	car2.Show();
}
