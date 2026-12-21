#include <iostream>
#include <iomanip>

using namespace std;


const bool TOWER_DEBUG_MODE = false; // "if(TOWER_DEBUG_MODE) "


class Tower
{
private:
	int yCoord;
	int xCoord;
	int hp;
	int maxhp;
	int buildCost;
	string name;
	bool isBuilt;

public:
	// constructor
	Tower(int y = 0, int x = 0, int hp = 99, int buildCost = 0, string name = "undefined")
	{
		yCoord = y;
		xCoord = x;
		this->hp = hp;
		maxhp = hp;
		this->buildCost = buildCost;
		this->name = name;
		isBuilt = false;

		if(TOWER_DEBUG_MODE) cout << "DEBUG || created " << name << " tower" << endl;
	}

	~Tower()
	{
		if (TOWER_DEBUG_MODE) cout << "DEBUG || deleted " << name << endl;
	}

	void ProgressBuilding();
	void Activate();

	bool TakeDamage()
	{
		hp--;
		return hp <= 0;
	}

	void Display()
	{
		const int display_spacing = 15;

		cout << left << setw(display_spacing) << "yCoord "    << yCoord    << endl
			         << setw(display_spacing) << "xCoord "    << xCoord    << endl
			         << setw(display_spacing) << "hp "        << hp        << endl
			         << setw(display_spacing) << "maxhp "     << maxhp     << endl
		 	         << setw(display_spacing) << "buildCost " << buildCost << endl
			         << setw(display_spacing) << "name "      << name      << endl
			         << setw(display_spacing) << "isBuilt "   << isBuilt   << endl;
	}
};

class Attacker : public Tower
{
private:


public:
	Attacker(int y, int x) : Tower(y, x, 3, 2, "Attacker")
	{
		//if (TOWER_DEBUG_MODE) cout << "DEBUG || created attacker" << endl;
	}

	void Activate();
};

class Shield : public Tower
{
private:
	

public:
	Shield(int y, int x) : Tower(y, x, 3, 1, "Shield")
	{

	}
};

class Battery : public Tower
{
private:
	int cooldown;

public:
	Battery(int y, int x) : Tower(y, x, 1, 2, "Battery")
	{
		cooldown = 3;
	}

	void Activate();
	void UseBattery();

	void Display()
	{
		const int display_spacing = 15;

		Tower::Display();
		cout << left << setw(display_spacing) << "cooldown " << cooldown << endl;
	}
};