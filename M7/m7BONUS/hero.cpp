// hero.cpp
// Name: Ashley Mitchell

#include <iostream>
#include <string>
using namespace std;

class Hero {
private:
    string name;
    int hp;
    int maxHp;

public:
    Hero(const string &heroName, int heroMaxHp);
    string getName() const;
    int getHp() const;
    int getMaxHp() const;
    void takeDamage(int amount);
    void heal(int amount);
};

void printHero(const Hero &h);

int main() {
    Hero ayla("Ayla", 100);
    Hero kael("Kael", 80);

    cout << "Start:" << endl;
    printHero(ayla);
    printHero(kael);

    // Test 1: damage past zero
    ayla.takeDamage(500);
    cout << "\nAyla takes 500 damage:" << endl;
    printHero(ayla);

    // Test 2: healing past the maximum
    kael.heal(500);
    cout << "\nKael heals 500:" << endl;
    printHero(kael);

    // Test 3: one normal change
    kael.takeDamage(30);
    cout << "\nKael takes 30 damage:" << endl;
    printHero(kael);

    return 0;
}

// A new hero starts with full HP. A bad max HP becomes 1.
Hero::Hero(const string &heroName, int heroMaxHp) {
    name = heroName;
    maxHp = (heroMaxHp > 0) ? heroMaxHp : 1;
    hp = maxHp;
}

string Hero::getName() const { return name; }
int Hero::getHp() const { return hp; }
int Hero::getMaxHp() const { return maxHp; }

// The rule lives here, not in main: hp stays from 0 up to maxHp.
void Hero::takeDamage(int amount) {
    if (amount < 0) return;        // refuse negative damage
    hp -= amount;
    if (hp < 0) hp = 0;
}

void Hero::heal(int amount) {
    if (amount < 0) return;        // refuse negative healing
    hp += amount;
    if (hp > maxHp) hp = maxHp;
}

void printHero(const Hero &h) {
    cout << h.getName() << ": " << h.getHp() << "/" << h.getMaxHp() << endl;
}