#include <iostream>

class Player{
    std::string name;
    std::string equipment;
    inline static int blood = 100;
    inline static int coin = 0;
    int x;
    int y;

    public:
    Player(std::string n, std::string e, int x, int y): name(n), equipment(e), x(x), y(y) {}
    
    std::string getName(){
        return name;
    }

    std::string getEquipment(){
        return equipment;
    }

    int getBlood(){
        return blood;
    }

    int getCoin() {
        return coin;
    }

    

};

class Enemy{
    std::string name;
    std::string equipment;
    int blood;
    int coin;
    int x;
    int y;

    friend Player;
};