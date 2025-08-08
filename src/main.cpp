#include <iostream>
#include <string>
#include <cmath> // For std::pow
#include <limits> // For numeric_limits

// --- Class Definitions ---
class Player {
public:
    long long gold;
    int keyboardAttackPower;
    int mouseAttackPower;

    Player() : gold(0), keyboardAttackPower(1), mouseAttackPower(1) {}

    long long getKeyboardUpgradeCost() const {
        return keyboardAttackPower * 10;
    }

    long long getMouseUpgradeCost() const {
        return mouseAttackPower * 10;
    }

    void upgradeKeyboard() {
        long long cost = getKeyboardUpgradeCost();
        if (gold >= cost) {
            gold -= cost;
            keyboardAttackPower++;
            std::cout << "Keyboard upgraded to level " << keyboardAttackPower << "!" << std::endl;
        } else {
            std::cout << "Not enough gold! Need " << cost << " gold." << std::endl;
        }
    }

    void upgradeMouse() {
        long long cost = getMouseUpgradeCost();
        if (gold >= cost) {
            gold -= cost;
            mouseAttackPower++;
            std::cout << "Mouse upgraded to level " << mouseAttackPower << "!" << std::endl;
        } else {
            std::cout << "Not enough gold! Need " << cost << " gold." << std::endl;
        }
    }
};

class Monster {
public:
    int level;
    long long maxHp;
    long long currentHp;

    Monster() : level(1) {
        setStatsForLevel();
    }

    void setStatsForLevel() {
        maxHp = static_cast<long long>(10 * std::pow(1.2, level - 1));
        if (maxHp < 10) maxHp = 10;
        currentHp = maxHp;
    }

    void takeDamage(int damage) {
        currentHp -= damage;
        if (currentHp < 0) currentHp = 0;
    }

    bool isDefeated() {
        return currentHp <= 0;
    }

    long long getGoldReward() {
        return level * 2;
    }

    void levelUp() {
        level++;
        setStatsForLevel();
    }
};

// --- UI and Game Loop ---

void displayState(const Player& player, const Monster& monster) {
    // Clear console (simple way)
    std::cout << "\033[2J\033[1;1H";

    std::cout << "--- Bongo Cat Slayer ---" << std::endl;
    std::cout << std::endl;

    // Monster Info
    std::cout << "--- Monster (Level " << monster.level << ") ---" << std::endl;
    std::cout << "HP: " << monster.currentHp << " / " << monster.maxHp << std::endl;
    std::cout << std::endl;

    // Player Info
    std::cout << "--- Player ---" << std::endl;
    std::cout << "Gold: " << player.gold << std::endl;
    std::cout << "Keyboard Attack: " << player.keyboardAttackPower << " (Cost: " << player.getKeyboardUpgradeCost() << "g)" << std::endl;
    std::cout << "Mouse Attack:    " << player.mouseAttackPower << " (Cost: " << player.getMouseUpgradeCost() << "g)" << std::endl;
    std::cout << std::endl;

    // Actions
    std::cout << "--- Actions ---" << std::endl;
    std::cout << "[k] Keyboard Attack  [m] Mouse Attack  [u] Upgrade  [q] Quit" << std::endl;
    std::cout << "Enter your action: ";
}

void handleUpgrade(Player& player) {
    std::cout << "\033[2J\033[1;1H";
    std::cout << "--- Upgrade Menu ---" << std::endl;
    std::cout << "Your Gold: " << player.gold << std::endl << std::endl;
    std::cout << "[k] Upgrade Keyboard (" << player.getKeyboardUpgradeCost() << "g)" << std::endl;
    std::cout << "[m] Upgrade Mouse (" << player.getMouseUpgradeCost() << "g)" << std::endl;
    std::cout << "[b] Back to main menu" << std::endl;
    std::cout << "Enter your choice: ";

    char choice;
    std::cin >> choice;

    switch(choice) {
        case 'k':
            player.upgradeKeyboard();
            break;
        case 'm':
            player.upgradeMouse();
            break;
        case 'b':
            return;
        default:
            std::cout << "Invalid choice." << std::endl;
    }

    // Pause to show result
    std::cout << "Press enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int main() {
    Player player;
    Monster monster;
    char input;
    std::cout << "start Game...";
    while (true) {
        displayState(player, monster);
        std::cin >> input;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (input) {
            case 'k':
                monster.takeDamage(player.keyboardAttackPower);
                std::cout << "You dealt " << player.keyboardAttackPower << " keyboard damage!" << std::endl;
                break;
            case 'm':
                monster.takeDamage(player.mouseAttackPower);
                std::cout << "You dealt " << player.mouseAttackPower << " mouse damage!" << std::endl;
                break;
            case 'u':
                handleUpgrade(player);
                continue; // Skip the monster check part for this loop
            case 'q':
                std::cout << "Thanks for playing!" << std::endl;
                return 0;
            default:
                std::cout << "Invalid command!" << std::endl;
                break;
        }

        if (monster.isDefeated()) {
            long long goldReward = monster.getGoldReward();
            std::cout << "You defeated the level " << monster.level << " monster! You earned " << goldReward << " gold." << std::endl;
            player.gold += goldReward;
            monster.levelUp();
            std::cout << "A new, stronger level " << monster.level << " monster appears!" << std::endl;
        }

        // Pause to show result
        std::cout << "Press enter to continue...";
        // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // This can be tricky
        std::cin.get(); // Wait for newline from previous input
        std::cin.get(); // Wait for user to press enter
    }

    return 0;
}
