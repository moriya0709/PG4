#include <map>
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
	std::map<WeaponId, WeaponState> weaponStates;

	auto canShoot = [](const WeaponState& state) {
		// 武器本体を持ち、弾も残っているか
		return state.hasWeapon && state.bulletCount > 0;
	};

	// 武器の登録
	weaponStates[WeaponId::Handgun].hasWeapon = true;
	// 弾の数
	weaponStates[WeaponId::Handgun].bulletCount += 12;
	weaponStates[WeaponId::SubmachineGun].bulletCount += 30;
	weaponStates[WeaponId::RocketLauncher].bulletCount += 5;

	// 発射処理
	const WeaponId selectedWeapon = WeaponId::Handgun;
	std::map<WeaponId, WeaponState>::iterator itWeapon = weaponStates.find(selectedWeapon);

	if (itWeapon != weaponStates.end() && canShoot(itWeapon->second)) {
		WeaponState& state = itWeapon->second;
		// 弾を１発消費して発射する
		--itWeapon->second.bulletCount;
		std::cout << "Fired\n";
	}

	// 一覧表示
	for (const auto& [weaponId, state] : weaponStates) {
		if (!state.hasWeapon) {
			continue;
		}

		std::cout << static_cast<int>(weaponId) << ": " << state.bulletCount << '\n';
	}

}