#include <cctype>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

constexpr double radius_m = 0.05;
constexpr double separation_m = 0.10;
constexpr double ticks_per_turn = 1000;
constexpr int gap_ms = 100;

struct Sample
{
  std::int64_t ms, left, right;
};

struct Pose
{
  double x = 0, y = 0, yaw = 0;

  void integrate(double left_mps, double right_mps, double seconds)
  {
    const double distance = (left_mps + right_mps) * 0.5 * seconds;
    const double turn = (right_mps - left_mps) * seconds / separation_m;
    const double half = turn / 2;
    const double chord = half == 0 ? distance : distance * std::sin(half) / half;
    x += chord * std::cos(yaw + half);
    y += chord * std::sin(yaw + half);
    yaw += turn;
  }
};

int main()
{
  const double meters_per_tick = 2 * std::acos(-1.0) * radius_m / ticks_per_turn;
  std::optional<Sample> base;
  Pose pose;
  std::cout << std::fixed << std::setprecision(9);
  std::string line;
  int line_number = 0;
  while (std::getline(std::cin, line))
  {
    ++line_number;
    std::istringstream input(line);
    Sample current;
    std::string extra;
    if (!(input >> current.ms) || !std::isspace(input.peek()) ||
        !(input >> current.left) || !std::isspace(input.peek()) ||
        !(input >> current.right) || input >> extra ||
        current.ms < 0 || (base && current.ms <= base->ms))
    {
      std::cerr << "Invalid sample or timestamp at line " << line_number << '\n';
      return 1;
    }

    const auto previous = base.value_or(current);
    const auto dt = current.ms - previous.ms;
    const auto dl = static_cast<long double>(current.left) - previous.left;
    const auto dr = static_cast<long double>(current.right) - previous.right;
    const bool gap = dt > gap_ms;
    const bool integrate = base.has_value() && !gap;
    std::cout << "sample_ms=" << current.ms << " base_ms=";
    if (base)
      std::cout << previous.ms;
    else
      std::cout << "NA";
    std::cout << " dt_ms=" << dt << " long_gap=" << gap
              << " integrated=" << integrate << std::setprecision(0)
              << " delta_left=" << dl << " delta_right=" << dr << std::setprecision(9);
    if (integrate)
    {
      const double seconds = dt / 1000.0;
      const double left = dl * meters_per_tick / seconds;
      const double right = dr * meters_per_tick / seconds;
      pose.integrate(left, right, seconds);
      std::cout << " left_mps=" << left << " right_mps=" << right;
    }
    else
    {
      std::cout << " left_mps=NA right_mps=NA";
    }
    base = current;
    std::cout << " x=" << pose.x << " y=" << pose.y << " yaw=" << pose.yaw
              << " next_base=" << base->ms << ',' << base->left << ',' << base->right << '\n';
  }
  return std::cin.bad() || !base || !std::cout.flush() ? 1 : 0;
}
