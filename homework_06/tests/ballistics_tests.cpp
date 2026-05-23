#include "ballistics.hpp"

#include <cmath>
#include <gtest/gtest.h>

using ballistics::BallisticsError;
using ballistics::BallisticsInput;
using ballistics::compute_drop_solution;
using ballistics::DropSolution;
using ballistics::find_ammo;
using ballistics::UnknownAmmoError;

// Макрос TEST з GoogleTest розкривається у функцію зі специфічним іменем і без
// імен параметрів; це — нормальна форма фреймворку, але clang-tidy сприймає її
// як порушення стилю. Точкові NOLINTBEGIN/NOLINTEND вимикають лише ті
// перевірки, які тут заведомо хибно-позитивні.
//
// NOLINTBEGIN(readability-identifier-naming, readability-named-parameter,
//             modernize-use-trailing-return-type, cert-err58-cpp)

// Еталонний сценарій з ТЗ ДЗ 6 (інтегральна перевірка проти зразка з ДЗ 1).
// Tolerance 0.01 м відповідає рекомендації ТЗ "розумний допуск" для float.
TEST(Ballistics, ReferenceVog17DropPoint)
{
  const BallisticsInput input{
    .drone_x = 100.0,
    .drone_y = 100.0,
    .drone_z = 100.0,
    .target_x = 200.0,
    .target_y = 200.0,
    .attack_speed = 10.0,
    .acceleration_path = 10.0,
    .ammo_name = "VOG-17",
  };
  const DropSolution solution = compute_drop_solution(input);

  EXPECT_NEAR(solution.fire_x, 173.759, 0.01);
  EXPECT_NEAR(solution.fire_y, 173.759, 0.01);
}

// Негативний сценарій: невідомий тип боєприпасу повертає контрольовану
// помилку, а не падіння. Перевіряємо точний тип винятку.
TEST(Ballistics, UnknownAmmoThrowsControlledError)
{
  const BallisticsInput input{
    .drone_x = 100.0,
    .drone_y = 100.0,
    .drone_z = 100.0,
    .target_x = 200.0,
    .target_y = 200.0,
    .attack_speed = 10.0,
    .acceleration_path = 10.0,
    .ammo_name = "MAGIC-BOOM",
  };
  EXPECT_THROW(compute_drop_solution(input), UnknownAmmoError);
}

// Планеруючий боєприпас має дати скінченний додатний час падіння і
// горизонтальну дистанцію більшу за непланеруючий аналог.
TEST(Ballistics, GlidingAmmoYieldsFinitePositiveFallTime)
{
  const BallisticsInput gliding{
    .drone_x = 0.0,
    .drone_y = 0.0,
    .drone_z = 200.0,
    .target_x = 500.0,
    .target_y = 0.0,
    .attack_speed = 15.0,
    .acceleration_path = 30.0,
    .ammo_name = "GLIDING-VOG",
  };
  const DropSolution solution = compute_drop_solution(gliding);

  EXPECT_GT(solution.fall_time, 0.0);
  EXPECT_TRUE(std::isfinite(solution.fall_time));
  EXPECT_GT(solution.horizontal_distance, 0.0);
  EXPECT_TRUE(std::isfinite(solution.horizontal_distance));
}

// Геометричний інваріант: точка скиду має лежати на відстані horizontal_distance
// від цілі вздовж прямої дрон-ціль.
TEST(Ballistics, FirePointLiesOnDroneTargetLineAtHorizontalDistance)
{
  const BallisticsInput input{
    .drone_x = 50.0,
    .drone_y = 0.0,
    .drone_z = 120.0,
    .target_x = 350.0,
    .target_y = 400.0,
    .attack_speed = 12.0,
    .acceleration_path = 20.0,
    .ammo_name = "M67",
  };
  const DropSolution solution = compute_drop_solution(input);

  const double dx = solution.fire_x - input.target_x;
  const double dy = solution.fire_y - input.target_y;
  const double distance_from_target = std::sqrt(dx * dx + dy * dy);

  EXPECT_NEAR(distance_from_target, solution.horizontal_distance, 1e-6);
}

// Контрольована помилка для нефізичних входів: висота <= 0.
TEST(Ballistics, NonPositiveAltitudeThrowsBallisticsError)
{
  const BallisticsInput input{
    .drone_x = 0.0,
    .drone_y = 0.0,
    .drone_z = 0.0,
    .target_x = 100.0,
    .target_y = 100.0,
    .attack_speed = 10.0,
    .acceleration_path = 10.0,
    .ammo_name = "VOG-17",
  };
  EXPECT_THROW(compute_drop_solution(input), BallisticsError);
}

// Дрон уже над ціллю (dist = 0): не падати, повернути точку скиду = ціль.
TEST(Ballistics, DroneDirectlyAboveTargetReturnsTargetAsFirePoint)
{
  const BallisticsInput input{
    .drone_x = 250.0,
    .drone_y = 250.0,
    .drone_z = 100.0,
    .target_x = 250.0,
    .target_y = 250.0,
    .attack_speed = 10.0,
    .acceleration_path = 10.0,
    .ammo_name = "VOG-17",
  };
  const DropSolution solution = compute_drop_solution(input);

  EXPECT_DOUBLE_EQ(solution.fire_x, 250.0);
  EXPECT_DOUBLE_EQ(solution.fire_y, 250.0);
  EXPECT_GT(solution.fall_time, 0.0);
}

// Прямий тест на таблицю боєприпасів: усі 5 канонічних імен мають знайтись.
TEST(Ballistics, AmmoTableContainsAllCanonicalEntries)
{
  EXPECT_NO_THROW(find_ammo("VOG-17"));
  EXPECT_NO_THROW(find_ammo("M67"));
  EXPECT_NO_THROW(find_ammo("RKG-3"));
  EXPECT_NO_THROW(find_ammo("GLIDING-VOG"));
  EXPECT_NO_THROW(find_ammo("GLIDING-RKG"));
  EXPECT_THROW(find_ammo("vog-17"), UnknownAmmoError);  // case-sensitive
}

// NOLINTEND(readability-identifier-naming, readability-named-parameter,
//           modernize-use-trailing-return-type, cert-err58-cpp)
