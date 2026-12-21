#include <iostream>
#include <iomanip>

using namespace std;


const bool ENEMY_DEBUG_MODE = false; // "if(ENEMY_DEBUG_MODE) "


class Enemy
{
private:
	int yCoord;
	int xCoord;
	int hp;
	int maxhp;
	int minSpeed;
	int maxSpeed;
	string name;

public:
	Enemy(int y = 0, int x = 9, int hp = 2, int minSpeed = 1, int maxSpeed = 3, string name = "Basic")
	{
		yCoord = y;
		xCoord = x;
		this->hp = hp;
		maxhp = hp;
		this->minSpeed = minSpeed;
		this->maxSpeed = maxSpeed;
		this->name = name;

		if (ENEMY_DEBUG_MODE) cout << "DEBUG || created " << name << " enemy" << endl;
	}

	~Enemy()
	{
		if (ENEMY_DEBUG_MODE) cout << "DEBUG || deleted " << name << endl;
	}

	void Move();
};

class Fast : public Enemy
{
private:

public:
	Fast(int y) : Enemy(y, 9, 2, 2, 4, "Fast")
	{

	}
};

class Tough : public Enemy
{
private:

public:
	Tough(int y) : Enemy(y, 9, 5, 1, 3, "Tough")
	{

	}
};