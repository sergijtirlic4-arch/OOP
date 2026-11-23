#include <iostream>
using namespace std;

class Transport
{
	string name;
	double speed;       
	double costPerKm;   

public:
	Transport();
	Transport(string n, double sp, double cost);
	virtual ~Transport();

	double GetSpeed() const;
	double GetCostPerKm() const;
	string GetName() const;

	virtual double CalcTime(double distance) const = 0;
	virtual double CalcCost(double distance, int passengers, double cargoWeight) const = 0;
	virtual void Print(double distance, int passengers, double cargoWeight) const = 0;
};

class Car : public Transport
{
	double fuelConsumption;

public:
	Car();
	Car(string n, double sp, double cost, double fuel);
	~Car();

	double CalcTime(double distance) const override;
	double CalcCost(double distance, int passengers, double cargoWeight) const override;
	void Print(double distance, int passengers, double cargoWeight) const override;
};

class Bicycle : public Transport
{
	bool hasTrunk;

public:
	Bicycle();
	Bicycle(string n, double sp, double cost, bool trunk);
	~Bicycle();

	double CalcTime(double distance) const override;
	double CalcCost(double distance, int passengers, double cargoWeight) const override;
	void Print(double distance, int passengers, double cargoWeight) const override;
};

class Cart : public Transport
{
	int horsesCount;

public:
	Cart();
	Cart(string n, double sp, double cost, int horses);
	~Cart();

	double CalcTime(double distance) const override;
	double CalcCost(double distance, int passengers, double cargoWeight) const override;
	void Print(double distance, int passengers, double cargoWeight) const override;
};

Transport::Transport() : name("Unknown"), speed(0), costPerKm(0) {}

Transport::Transport(string n, double sp, double cost) : name(n), speed(sp), costPerKm(cost) {}

Transport::~Transport() {}

double Transport::GetSpeed() const { return speed; }
double Transport::GetCostPerKm() const { return costPerKm; }
string Transport::GetName() const { return name; }

void Transport::Print(double distance, int passengers, double cargoWeight) const
{
	cout << "Transport: " << name << endl;
	cout << "Distance: " << distance << " km | Passengers: " << passengers << " | Cargo: " << cargoWeight << " kg" << endl;
	cout << "Time: " << CalcTime(distance) << " hours" << endl;
	cout << "Total cost: " << CalcCost(distance, passengers, cargoWeight) << " UAH" << endl;
}


Car::Car() : Transport(), fuelConsumption(0) {}

Car::Car(string n, double sp, double cost, double fuel) : Transport(n, sp, cost), fuelConsumption(fuel) {}

Car::~Car() {}

double Car::CalcTime(double distance) const
{
	return distance / GetSpeed();
}

double Car::CalcCost(double distance, int passengers, double cargoWeight) const
{
	return (distance * GetCostPerKm()) + (passengers * 15.0) + (cargoWeight * 0.5 * fuelConsumption);
}

void Car::Print(double distance, int passengers, double cargoWeight) const
{
	cout << "--- Car ---" << endl;
	Transport::Print(distance, passengers, cargoWeight);
	cout << endl;
}

Bicycle::Bicycle() : Transport(), hasTrunk(false) {}

Bicycle::Bicycle(string n, double sp, double cost, bool trunk) : Transport(n, sp, cost), hasTrunk(trunk) {}

Bicycle::~Bicycle() {}

double Bicycle::CalcTime(double distance) const
{
	return distance / GetSpeed();
}

double Bicycle::CalcCost(double distance, int passengers, double cargoWeight) const
{
	double cargoFee = hasTrunk ? (cargoWeight * 0.2) : (cargoWeight * 1.0);
	return (distance * GetCostPerKm()) + (passengers * 5.0) + cargoFee;
}

void Bicycle::Print(double distance, int passengers, double cargoWeight) const
{
	cout << "--- Bicycle ---" << endl;
	Transport::Print(distance, passengers, cargoWeight);
	cout << endl;
}


Cart::Cart() : Transport(), horsesCount(1) {}

Cart::Cart(string n, double sp, double cost, int horses) : Transport(n, sp, cost), horsesCount(horses) {}

Cart::~Cart() {}

double Cart::CalcTime(double distance) const
{
	return distance / GetSpeed();
}

double Cart::CalcCost(double distance, int passengers, double cargoWeight) const
{
	return (distance * GetCostPerKm() * horsesCount) + (passengers * 10.0) + (cargoWeight * 0.3);
}

void Cart::Print(double distance, int passengers, double cargoWeight) const
{
	cout << "--- Cart ---" << endl;
	Transport::Print(distance, passengers, cargoWeight);
	cout << endl;
}


int main()
{
	double distance = 60.0;
	int passengers = 2;
	double cargoWeight = 30.0;

	Transport* list[3];
	list[0] = new Car("Sedan", 80.0, 12.0, 1.2);
	list[1] = new Bicycle("Mountain Bike", 20.0, 1.5, true);
	list[2] = new Cart("Wooden Cart", 10.0, 5.0, 2);

	for (int i = 0; i < 3; i++)
	{
		list[i]->Print(distance, passengers, cargoWeight);
	}

	for (int i = 0; i < 3; i++)
	{
		delete list[i];
	}
}
