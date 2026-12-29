#include "exworld/save.hpp"
#include <cassert>

int main() {
    using namespace exworld;
    exgine::Runtime runtime;
    auto& entities = runtime.state().entities;
    const auto person = entities.create(exgine::NodeKind::Player, "Player");
    const auto car = entities.create(exgine::NodeKind::Vehicle, "Car");
    Player player;
    player.bind(runtime, person, exgine::invalid_character);
    assert(player.try_enter_vehicle(car, 1.f, runtime));
    player.update({}, 2.f, runtime);
    WantedSystem wanted;
    wanted.add_heat(37.5f);
    SaveSystem saves;
    auto data = saves.save(player, wanted, 12.5, runtime);
    player.bind(runtime, person, exgine::invalid_character);
    wanted.reset();
    double time = 0;
    assert(saves.load(data, player, wanted, time, runtime));
    assert(player.mode() == PlayerMode::InVehicle && player.current_vehicle() == car);
    assert(wanted.heat() == 37.5f && wanted.level() == WantedLevel::Level2);
    assert(time == 12.5);
    assert(player.try_exit_vehicle(1.f, runtime));
    player.update({}, 2.f, runtime);
    assert(entities.destroy(car));
    time = 17;
    assert(!saves.load(data, player, wanted, time, runtime));
    assert(time == 17 && player.mode() == PlayerMode::OnFoot);
}
