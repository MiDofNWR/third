#include "AnimatedFilm.h"
#include "Cinema.h"
#include "FeatureFilm.h"
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace miit::cinema;

void require(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
template<class Exception, class Function> void expectThrow(Function action)
{
    try { action(); } catch (const Exception&) { return; }
    throw std::runtime_error("Ожидаемое исключение не возникло.");
}
int main()
{
    try
    {
        auto film = std::make_shared<FeatureFilm>(1, "Фильм", "Описание", std::vector<std::string>{"Актёр"}, std::vector<std::string>{"Режиссёр"}, 12);
        auto animation = std::make_shared<AnimatedFilm>(2, "Мультфильм", "Описание", std::vector<std::string>{}, std::vector<std::string>{}, 0);
        Cinema cinema;
        cinema.addFilm(film); cinema.addFilm(animation);
        require(cinema.getFilms()[0]->getType() != cinema.getFilms()[1]->getType(), "Полиморфизм");
        cinema.addSession(Session(1, film, 1, "2026-12-18", "12:00", 12345, 2));
        cinema.addSession(Session(2, animation, 2, "2026-12-18", "12:00", 20000, 1));
        cinema.addSession(Session(3, film, 1, "2026-12-19", "12:00", 10000, 2));
        require(cinema.sessionsAt("2026-12-18", "12:00").size() == 2, "Поиск сеансов");
        require(cinema.sessionsOn("2026-12-18").size() == 2, "Поиск по дате");
        expectThrow<std::invalid_argument>([&]{ cinema.sellTicket(1, 1, 11); });
        expectThrow<std::out_of_range>([&]{ cinema.sellTicket(1, 3, 20); });
        require(cinema.findSession(1).getSales().empty(), "Неуспешная продажа записана");
        Ticket ticket = cinema.sellTicket(1, 1, 12);
        require(ticket.getPriceKopecks() == 12345 && ticket.getSeat() == 1, "Состав билета");
        expectThrow<std::invalid_argument>([&]{ cinema.sellTicket(1, 1, 20); });
        cinema.sellTicket(1, 2, 20);
        require(cinema.findSession(1).getAvailableSeats() == 0 && cinema.findSession(1).getSales().size() == 2, "Учёт продаж");
        require(cinema.findSession(2).getSales().empty(), "Продажи разных сеансов смешаны");
        expectThrow<std::invalid_argument>([&]{ cinema.addFilm(film); });
        expectThrow<std::invalid_argument>([&]{ cinema.addSession(Session(9, film, 1, "2026-12-18", "12:00", 1, 1)); });
        expectThrow<std::out_of_range>([&]{ cinema.findFilm(99); });
        expectThrow<std::out_of_range>([&]{ cinema.sellTicket(99, 1, 18); });
        std::cout << "Все проверки пройдены.\n";
    }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
