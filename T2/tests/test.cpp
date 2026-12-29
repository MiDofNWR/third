#include "Cinema.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>

int main() {
    const FeatureFilm film("Фильм", "Сюжет", {"Актёр"}, {"Режиссёр"}, 16, "Драма");
    const AnimatedFilm cartoon("Мультфильм", "История", {"Актёр озвучивания"}, {"Режиссёр"}, 0, "Рисованная");
    Cinema cinema;
    assert(cinema.addFilm(film));
    assert(cinema.addFilm(cartoon));
    assert(!cinema.addFilm(film));
    assert(cinema.getFilmCount() == 2);
    assert(cinema.getFilm(0).description().find("Актёр") != std::string::npos);
    assert(cinema.getFilm(1).description().find("Анимационный фильм") != std::string::npos);
    assert(cinema.findFilm("Нет") == nullptr);
    assert(cinema.addSession(Session(1, film, "2026-12-18", "14:00", 1, 1, 300)));
    assert(cinema.addSession(Session(2, cartoon, "2026-12-18", "14:00", 2, 5, 200)));
    assert(!cinema.addSession(Session(1, film, "2026-12-18", "18:00", 1, 1, 300)));
    assert(!cinema.addSession(Session(3, film, "2026-12-18", "18:00", 1, 0, 300)));
    assert(cinema.sessionsAt("2026-12-18", "14:00").size() == 2);
    assert(cinema.sessionsAt("2026-12-18", "14:00")[0].find("16+") != std::string::npos);
    assert(cinema.filmsInHall("2026-12-18", 2).size() == 1);
    assert(cinema.filmsInHall("2026-12-19", 2).empty());
    assert(cinema.findSession(1)->getPrice() == 300);
    assert(!cinema.sellTicket(1, "Мультфильм"));
    assert(!cinema.sellTicket(999, "Фильм"));
    assert(cinema.sellTicket(1, "Фильм"));
    assert(!cinema.sellTicket(1, "Фильм"));
    assert(cinema.findSession(1)->getSold() == 1);
    assert(cinema.findSession(2)->getSold() == 0);
    assert(cinema.salesReport()[0].find("Выручка: 300") != std::string::npos);
    std::cout << "Все проверки пройдены\n";
}
