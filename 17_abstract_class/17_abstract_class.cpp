#include <iostream>
using namespace std;

class Employer
{
	string name;
	string surname;
	int age;

public:

	Employer();
	Employer(string n, string s, int a);
	virtual ~Employer();

	virtual void Print() const = 0;
};

class Worker : public Employer
{
	string specialty;

public:

	Worker(string n, string s, int a, string sp);
	~Worker();

	void Print() const override;
};

class Manager : public Employer
{
	string departament;

public:

	Manager(string n, string s, int a, string d);
	~Manager();

	void Print() const override;
};

class President : public Employer
{
	string company;

public:

	President(string n, string s, int a, string c);
	~President();

	void Print() const override;
};


Employer::Employer():name("no name"), surname("no surname"), age(0){}

Employer::Employer(string n, string s, int a):name(n), surname(s), age(a) {}

Employer::~Employer(){}

void Employer::Print() const
{
	cout << "Name: " << name << endl;
	cout << "Surname: " << surname << endl;
	cout << "Age: " << age << endl;
}

Worker::Worker(string n, string s, int a, string sp) : Employer(n, s, a), specialty(sp) {}

Worker::~Worker(){}

void Worker::Print() const
{
	cout << "--- Worker ---" << endl;
	Employer::Print();
	cout << "Specialty: " << specialty << endl << endl;
}

Manager::Manager(string n, string s, int a, string d) : Employer(n, s, a), departament(d) {}

Manager::~Manager(){}

void Manager::Print() const
{
	cout << "--- Manager ---" << endl;
	Employer::Print();
	cout << "Departament: " << departament << endl << endl;
}

President::President(string n, string s, int a, string c) : Employer(n, s, a), company(c) {}

President::~President(){}

void President::Print() const
{
	cout << "--- President ---" << endl;
	Employer::Print();
	cout << "Company: " << company << endl << endl;
}

int main()
{
	Employer* staff[3];
	staff[0] = new President("Olexandr", "Kovalenko", 48, "TechCorp");
	staff[1] = new Manager("Iryna", "Melnyk", 34, "Marketing");
	staff[2] = new Worker("Dmytro", "Bondarenko", 29, "Engineer");

	for (int i = 0; i < 3; i++)
	{
		staff[i]->Print();
	}

	for (int i = 0; i < 3; i++)
	{
		delete staff[i];
	}
}
