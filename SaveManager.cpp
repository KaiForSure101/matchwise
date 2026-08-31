#include "SaveManager.h"
#include "Player.h"
#include <fstream>
#include <sstream>
#include <limits>

bool SaveManager::save(const Player& player, const std::string& filePath) {
    std::ofstream output(filePath);
    if (!output.is_open()) {
        return false;
    }

    output << player.getHealth() << '\n';
    output << player.getEnergy() << '\n';
    output << player.getStress() << '\n';
    output << player.getHappiness() << '\n';
    output << player.getKnowledge() << '\n';
    output << player.getMoney() << '\n';
    output << player.getGpa() << '\n';
    output << player.getDay() << '\n';
    output << player.getCurrentTime() << '\n';
    output << player.getX() << '\n';
    output << player.getY() << '\n';
    return output.good();
}

bool SaveManager::load(Player& player, const std::string& filePath) {
    std::ifstream input(filePath);
    if (!input.is_open()) {
        return false;
    }

    int health;
    int energy;
    int stress;
    int happiness;
    int knowledge;
    int money;
    double gpa;
    int day;
    int currentTime = 8 * 60;
    int x = Player::STARTING_X;
    int y = Player::STARTING_Y;

    if (!(input >> health >> energy >> stress >> happiness >> knowledge >> money >> gpa >> day)) {
        return false;
    }

    if (!(input >> currentTime)) {
        return false;
    }

    input >> x >> y;
    if (input.fail()) {
        input.clear();
        x = Player::STARTING_X;
        y = Player::STARTING_Y;
    }

    player.reset();
    player.applyHealth(health - player.getHealth());
    player.applyEnergy(energy - player.getEnergy());
    player.applyStress(stress - player.getStress());
    player.applyHappiness(happiness - player.getHappiness());
    player.applyKnowledge(knowledge - player.getKnowledge());
    player.applyMoney(money - player.getMoney());
    player.applyGpa(gpa - player.getGpa());
    player.setDay(day);
    player.setCurrentTime(currentTime);
    player.setPosition(x, y);
    player.clampStats();

    return true;
}

bool SaveManager::saveExtended(const Player& player, const std::vector<NPC>& npcs, const std::string& filePath) {
    std::ofstream output(filePath);
    if (!output.is_open()) return false;

    // Write player data first (same as before)
    output << player.getHealth() << '\n';
    output << player.getEnergy() << '\n';
    output << player.getStress() << '\n';
    output << player.getHappiness() << '\n';
    output << player.getKnowledge() << '\n';
    output << player.getMoney() << '\n';
    output << player.getGpa() << '\n';
    output << player.getDay() << '\n';
    output << player.getCurrentTime() << '\n';
    output << player.getX() << '\n';
    output << player.getY() << '\n';

    // Append NPC data
    output << npcs.size() << '\n';
    for (const auto& n : npcs) {
        // Write as: name relationship x y
        output << n.name << '\n';
        output << n.relationship << ' ' << n.lastKnownX << ' ' << n.lastKnownY << '\n';
    }

    return output.good();
}

bool SaveManager::loadExtended(Player& player, std::vector<NPC>& npcs, const std::string& filePath) {
    std::ifstream input(filePath);
    if (!input.is_open()) return false;

    int health;
    int energy;
    int stress;
    int happiness;
    int knowledge;
    int money;
    double gpa;
    int day;
    int currentTime = 8 * 60;
    int x = Player::STARTING_X;
    int y = Player::STARTING_Y;

    if (!(input >> health >> energy >> stress >> happiness >> knowledge >> money >> gpa >> day)) {
        return false;
    }

    if (!(input >> currentTime)) {
        return false;
    }

    input >> x >> y;
    if (input.fail()) {
        input.clear();
        x = Player::STARTING_X;
        y = Player::STARTING_Y;
    }

    // Now attempt to read NPC count. If there's no more data, treat as older save and leave npcs as-is.
    int npcCount = 0;
    if (!(input >> npcCount)) {
        // older save format: restore player and return true
        player.reset();
        player.applyHealth(health - player.getHealth());
        player.applyEnergy(energy - player.getEnergy());
        player.applyStress(stress - player.getStress());
        player.applyHappiness(happiness - player.getHappiness());
        player.applyKnowledge(knowledge - player.getKnowledge());
        player.applyMoney(money - player.getMoney());
        player.applyGpa(gpa - player.getGpa());
        player.setDay(day);
        player.setCurrentTime(currentTime);
        player.setPosition(x, y);
        player.clampStats();
        return true;
    }

    // consume the rest of line after npcCount
    input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Read NPC entries
    npcs.clear();
    for (int i = 0; i < npcCount; ++i) {
        std::string name;
        if (!std::getline(input, name)) break;
        int rel = 35;
        int lx = Player::STARTING_X;
        int ly = Player::STARTING_Y;
        if (!(input >> rel >> lx >> ly)) {
            // If parsing fails, reset stream and break
            input.clear();
            input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            rel = 35;
            lx = Player::STARTING_X;
            ly = Player::STARTING_Y;
        } else {
            // consume endline after numbers
            input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        NPC n(name, rel);
        n.lastKnownX = lx;
        n.lastKnownY = ly;
        npcs.push_back(n);
    }

    // Restore player
    player.reset();
    player.applyHealth(health - player.getHealth());
    player.applyEnergy(energy - player.getEnergy());
    player.applyStress(stress - player.getStress());
    player.applyHappiness(happiness - player.getHappiness());
    player.applyKnowledge(knowledge - player.getKnowledge());
    player.applyMoney(money - player.getMoney());
    player.applyGpa(gpa - player.getGpa());
    player.setDay(day);
    player.setCurrentTime(currentTime);
    player.setPosition(x, y);
    player.clampStats();

    return true;
}
