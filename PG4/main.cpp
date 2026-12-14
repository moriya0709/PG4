#include <unordered_map>
#include <utility>
#include <iostream>
#include <unordered_set>

void ApplyDamage(int damage) {
	std::cout << "Damage: " << damage << '\n';
}

int main() {
	// 武器
	struct WeaponState {
		bool hasWeapon = false;
		int bulletCount = 0;
	};

	enum class WeaponId {
		Handgun = 100,
		SubmachineGun = 300,
		RocketLauncher = 900,
	};
	std::unordered_map<WeaponId, WeaponState> weaponStates;

	std::unordered_set<int> contactCharacters;
	int enemyA = 101;
	int enemyB = 205;

	// 接触開始時の処理
	auto OnContactBegin = [&](int characterNo) {
		contactCharacters.insert(characterNo);
	};
	// 接触終了時の処理
	auto OnContactEnd = [&](int characterNo) {
		contactCharacters.erase(characterNo);
	};
	// 重複ダメージを防ぐ判定処理
	auto OnContact = [&](int characterNo) {
		// まだ接触記録が無い相手の場合だけダメージを与える
		if (!contactCharacters.contains(characterNo)) {
			ApplyDamage(10);
			contactCharacters.insert(characterNo); // 接触中として記録
		}
	};

	// 接触開始
	OnContactBegin(enemyA);
	OnContactBegin(enemyB);

	// 接触処理
	OnContact(enemyA);
	std::cout << contactCharacters.size() << '\n';

	// 接触終了
	OnContactEnd(enemyA);
	for (int characterNo : contactCharacters) {
		std::cout << "NotContactEnemyID: " << characterNo << '\n';
	}

}