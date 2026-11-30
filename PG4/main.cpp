#include <unordered_map>
#include <utility>
#include <iostream>

int main() {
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

	auto canShoot = [](const WeaponState& state) {
		// 武器本体を持ち、弾も残っているか
		return state.hasWeapon && state.bulletCount > 0;
	};

	const WeaponId selectedWeapon = WeaponId::Handgun;
	
	// 弾を拾う
	weaponStates[selectedWeapon].bulletCount += 2;
	// 武器本体を拾う
	weaponStates[selectedWeapon].hasWeapon = true;


	// 発射処理
	auto itWeapon = weaponStates.find(selectedWeapon);
	if (itWeapon != weaponStates.end()) {
		WeaponState& state = itWeapon->second;

		if (canShoot(state)) {
			// 弾を1発消費して発射する
			--state.bulletCount;
			std::cout << "Fired\n";
		}

		// 武器を捨てる
		state.hasWeapon = false;
	}

	// 一覧表示
	for (const auto& [weaponId, state] : weaponStates) {
		std::cout << "ID: " << static_cast<int>(weaponId)
			<< ", hasWeapon: " << std::boolalpha << state.hasWeapon
			<< ", bulletCount: " << state.bulletCount << '\n';
	}

}