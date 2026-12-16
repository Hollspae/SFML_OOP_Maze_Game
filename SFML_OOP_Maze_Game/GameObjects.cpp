#include "GameObjects.h"
#include "Game.h"

string GameObjectBase::GetName()
{
	return name;
}

void GameObjectBase::Draw(sf::Vector2f position)
{
	sprite.setPosition(position);
	if (window)
		window->draw(sprite);
}

int GameObjectBase::GetDrawingPriority()
{
	return 1;
}

int GameObjectBase::checkMonsterCollision(GameObject* conflictedObject) {
	if (conflictedObject->GetName() == "Monster")
	{
		return true;
	}
	return false;
}
static sf::Vector2i findPlayer() {
	for (int y = 0; y < Game::maze.GetHeight(); ++y)
		for (int x = 0; x < Game::maze.GetWidth(); ++x)
			if (Game::maze.levelMap[y][x] &&
				Game::maze.levelMap[y][x]->GetName() == "Player")
				return { x, y };
	return { -1, -1 };
}

void GameObjectBase::LoadTexture(string fileName)
{
	texture.loadFromFile(fileName);
	sprite.setTexture(texture);
}


GameObjectBase::~GameObjectBase()
{
	if (GetName() == "Player") Game::players--;
	else if (GetName() == "Wall") Game::walls--;
	else if (GetName() == "Door") Game::doors--;
	else if (GetName() == "Coin") Game::coins--;
	else if (GetName() == "Diamond") Game::diamond--;
	else if (GetName() == "Time") Game::time--;
	else if (GetName() == "BonusThief") Game::bonusThief--;
	else if (GetName() == "TimeFag") Game::timeFag--;
	else if (GetName() == "Monster") Game::monster--;
	else if (GetName() == "Bomb") Game::bomb--;
}

Player::Player()
{
	name = "Player";
	LoadTexture("assets\\bitmaps\\player.png");
	Game::players++;
}

GameObjectCommand Player::Act(int x, int y, sf::Event event)
{
	auto canMove = [](GameObject* obj) {
		return (obj == nullptr) || (obj->GetName() == "Coin")
			|| (obj->GetName() == "Door" || (obj->GetName() == "Diamond")
				|| (obj->GetName() == "Time") || (obj->GetName() == "BonusThief")
				|| (obj->GetName() == "TimeFag") || (obj->GetName() == "Monster")
				|| (obj->GetName() == "Bomb"));
		};

	if (event.type == sf::Event::KeyPressed)
	{
		switch (event.key.code)
		{
		case sf::Keyboard::Key::Left:
			if (x > 0 && canMove(Game::maze.levelMap[y][x - 1]))
			{
				return GameObjectCommand{ -1,0, this };
			}
			break;
		case sf::Keyboard::Key::Right:
			if (x < Game::maze.GetWidth() - 1 && canMove(Game::maze.levelMap[y][x + 1]))
			{
				return GameObjectCommand{ 1,0, this };
			}
			break;
		case sf::Keyboard::Key::Up:
			if (y > 0 && canMove(Game::maze.levelMap[y - 1][x]))
			{
				return GameObjectCommand{ 0,-1, this };
			}
			break;
		case sf::Keyboard::Key::Down:
			if (y < Game::maze.GetHeight() - 1 && canMove(Game::maze.levelMap[y + 1][x]))
			{
				return GameObjectCommand{ 0,1, this };
			}
			break;
		}
	}
	return GameObjectCommand{ 0,0, this };
}

bool Player::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Monster" || conflictedObject->GetName() == "Bomb") {
		Game::isOver = true;
		return true;
	}
	return false;
}

int Player::GetDrawingPriority()
{
	return 10;
}

Wall::Wall()
{
	name = "Wall";
	LoadTexture("assets\\bitmaps\\wall.png");
	Game::walls++;
}

GameObjectCommand Wall::Act(int x, int y, sf::Event event)
{
	return GameObjectCommand{ 0,0, this };
}

bool Wall::DeadInConflict(GameObject* conflictedObject)
{
	return false;
}

Door::Door()
{
	name = "Door";
	LoadTexture("assets\\bitmaps\\door.png");
	Game::doors++;
}


GameObjectCommand Door::Act(int x, int y, sf::Event event)
{
	return GameObjectCommand{ 0,0, this };
}

bool Door::DeadInConflict(GameObject* conflictedObject)
{
	Game::isOver = true;
	return (conflictedObject->GetName() == "Player");
}

Coin::Coin()
{
	name = "Coin";
	LoadTexture("assets\\bitmaps\\coin.png");
	Game::coins++;
}

GameObjectCommand Coin::Act(int x, int y, sf::Event event)
{
	return GameObjectCommand{ 0, 0, this };
}

bool Coin::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Player")
	{
		Game::score += 100;
		return true;
	}
	checkMonsterCollision(conflictedObject);

}

Diamond::Diamond()
{
	name = "Diamond";
	LoadTexture("assets\\bitmaps\\diamond.png");
	Game::diamond++;
}
GameObjectCommand Diamond::Act(int x, int y, sf::Event event)
{
	return GameObjectCommand{ 0, 0, this };
}

bool Diamond::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Player") {
		Game::score += 300;
		return true;
	}
	checkMonsterCollision(conflictedObject);
	return false;
}

Time::Time()
{
	name = "Time";
	LoadTexture("assets\\bitmaps\\time.png");
	Game::time++;
}
GameObjectCommand Time::Act(int x, int y, sf::Event event)
{
	return GameObjectCommand{ 0, 0, this };
}
bool Time::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Player") {
		Game::timeLeft += 10000;
		return true;
	}
	checkMonsterCollision(conflictedObject);
	return false;
}

BonusThief::BonusThief()
{
	name = "Time";
	LoadTexture("assets\\bitmaps\\BonusThief.png");
	Game::time++;
}
GameObjectCommand BonusThief::Act(int x, int y, sf::Event event)
{
	return GameObjectCommand{ 0, 0, this };
}
bool BonusThief::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Player") {
		Game::score -= 200;
		if (Game::score < 0) {
			Game::score = 0;
		}
		return true;
	}
	return false;
}

TimeFag::TimeFag() {
	name = "TimeFag";
	LoadTexture("assets\\bitmaps\\TimeFag.png");
	Game::timeFag++;
}
GameObjectCommand TimeFag::Act(int x, int y, sf::Event event)
{
	return GameObjectCommand{ 0, 0, this };
}
bool TimeFag::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Player") {
		Game::timeLeft -= 7000;

		return true;
	}
	return false;
}

Monster::Monster() {
	name = "Monster";
	LoadTexture("assets\\bitmaps\\monster.png");
	Game::monster++;
}
GameObjectCommand Monster::Act(int x, int y, sf::Event event) {
	sf::Vector2i p = findPlayer();
	if (p.x == -1) return GameObjectCommand{ 0, 0, this };

	auto canMove = [](GameObject* obj) {
		return (obj == nullptr) || (obj->GetName() == "Player") ||
			(obj->GetName() == "Coin") || (obj->GetName() == "Diamond") ||
			(obj->GetName() == "Time") || (obj->GetName() == "BonusThief") ||
			(obj->GetName() == "TimeFag") || (obj->GetName() == "Bomb") ||
			(obj->GetName() == "Monster");
		};

	int dx = 0, dy = 0;

	if (p.x > x && canMove(Game::maze.levelMap[y][x + 1])) dx = 1;
	else if (p.x < x && canMove(Game::maze.levelMap[y][x - 1])) dx = -1;
	else if (p.y > y && canMove(Game::maze.levelMap[y + 1][x])) dy = 1;
	else if (p.y < y && canMove(Game::maze.levelMap[y - 1][x])) dy = -1;

	return GameObjectCommand{ dx, dy, this };
}
bool Monster::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Bomb" || conflictedObject->GetName() == "Monster") {
		return true;
	}
	return false;
}
Bomb::Bomb() {
	name = "Bomb";
	LoadTexture("assets\\bitmaps\\mina.png");
	Game::bomb++;
}
GameObjectCommand Bomb::Act(int x, int y, sf::Event event) {

	return GameObjectCommand{ 0, 0, this };
}
bool Bomb::DeadInConflict(GameObject* conflictedObject)
{
	if (conflictedObject->GetName() == "Player" || conflictedObject->GetName() == "Monster") {
		return true;
	}
	return false;
}