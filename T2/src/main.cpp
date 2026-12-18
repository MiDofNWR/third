#include "AnimatedFilm.h"
#include "Cinema.h"
#include "FeatureFilm.h"
#include <clocale>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>

using namespace miit::cinema;

/** @brief Считать целое число или сообщить об ошибке ввода. */
int getValue()
{
    int value;
    if (!(std::cin >> value)) throw std::runtime_error("Ошибка ввода целого числа.");
    return value;
}

/** @brief Получить сегодняшнюю дату компьютера в формате ГГГГ-ММ-ДД. */
std::string today()
{
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    if (!local) throw std::runtime_error("Не удалось определить дату.");
    std::ostringstream result;
    result << std::put_time(local, "%Y-%m-%d");
    return result.str();
}

/** @brief Напечатать цену, заданную в копейках. */
void printPrice(int price)
{
    std::cout << price / 100 << ',' << std::setfill('0') << std::setw(2) << price % 100
              << std::setfill(' ') << " руб.";
}

/** @brief Вывести сведения о сеансе. */
void printSession(const Session& session)
{
    std::cout << "Сеанс " << session.getId() << ": зал " << session.getHall()
              << ", " << session.getTime() << ", " << session.getFilm().getTitle()
              << " (" << session.getFilm().getAgeLimit() << "+), цена ";
    printPrice(session.getPriceKopecks());
    std::cout << ", свободно " << session.getAvailableSeats() << " из " << session.getCapacity() << '\n';
}

/** @brief Показать список людей, связанных с фильмом. */
void printNames(const std::vector<std::string>& names)
{
    if (names.empty()) { std::cout << "не указаны"; return; }
    for (size_t i = 0; i < names.size(); ++i)
    {
        if (i != 0) std::cout << ", ";
        std::cout << names[i];
    }
}

/** @brief Выполнить пример работы кинотеатра. */
int main()
{
    std::setlocale(LC_ALL, "");
    try
    {
        const std::string date = today();
        Cinema cinema;
        auto first = std::make_shared<FeatureFilm>(1, "Путешествие к звёздам", "Экипаж отправляется исследовать далёкую планету.",
            std::vector<std::string>{"Анна Орлова", "Дмитрий Волков"}, std::vector<std::string>{"Иван Миронов"}, 12);
        auto second = std::make_shared<AnimatedFilm>(2, "Лесные друзья", "Друзья помогают жителям волшебного леса.",
            std::vector<std::string>{"Мария Белова", "Олег Соколов"}, std::vector<std::string>{"Елена Светлова"}, 0);
        cinema.addFilm(first);
        cinema.addFilm(second);
        cinema.addSession(Session(1, first, 1, date, "12:00", 35000, 5));
        cinema.addSession(Session(2, second, 2, date, "12:00", 25000, 4));
        cinema.addSession(Session(3, first, 2, date, "16:00", 40000, 4));

        std::cout << "Демонстрационные фильмы на " << date << ":\n";
        // Полиморфный обход коллекции объектов базового типа Film.
        for (const std::shared_ptr<const Film>& film : cinema.getFilms())
            std::cout << film->getId() << ": " << film->getTitle() << " — " << film->getType()
                      << ", " << film->getAgeLimit() << "+\n";
        while (true)
        {
            std::cout << "\n1 — Сеансы на время\n2 — Сегодняшние сеансы по залам\n"
                      << "3 — Цена сеанса\n4 — Информация о фильме\n5 — Купить билет\n"
                      << "6 — Продажи по сеансам\n0 — Выход\nВыбор: ";
            int choice;
            if (!(std::cin >> choice))
            {
                if (std::cin.eof()) break;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Введите число.\n";
                continue;
            }
            if (choice == 0) break;
            try
            {
                if (choice == 1)
                {
                    std::cout << "Время начала (ЧЧ:ММ): ";
                    std::string time;
                    if (!(std::cin >> time)) throw std::runtime_error("Ошибка ввода времени.");
                    auto found = cinema.sessionsAt(date, time);
                    if (found.empty()) std::cout << "Сеансов на это время нет.\n";
                    for (const Session& session : found) printSession(session);
                }
                else if (choice == 2)
                {
                    auto found = cinema.sessionsOn(date);
                    if (found.empty()) std::cout << "На сегодня сеансов нет.\n";
                    for (const Session& session : found) printSession(session);
                }
                else if (choice == 3)
                {
                    std::cout << "Номер сеанса: ";
                    printSession(cinema.findSession(getValue()));
                }
                else if (choice == 4)
                {
                    std::cout << "Номер фильма: ";
                    const Film& film = cinema.findFilm(getValue());
                    std::cout << film.getTitle() << " (" << film.getType() << ", " << film.getAgeLimit() << "+)\n"
                              << "Описание: " << film.getDescription() << "\nАктёры: ";
                    printNames(film.getActors());
                    std::cout << "\nРежиссёры: ";
                    printNames(film.getDirectors());
                    std::cout << '\n';
                }
                else if (choice == 5)
                {
                    std::cout << "Номер сеанса: "; int id = getValue();
                    const Session& session = cinema.findSession(id);
                    printSession(session);
                    std::cout << "Номер места (1–" << session.getCapacity() << "): "; int seat = getValue();
                    std::cout << "Возраст зрителя: "; int age = getValue();
                    Ticket ticket = cinema.sellTicket(id, seat, age);
                    std::cout << "Билет продан: сеанс " << ticket.getSessionId() << ", место " << ticket.getSeat() << ", цена ";
                    printPrice(ticket.getPriceKopecks());
                    std::cout << '\n';
                }
                else if (choice == 6)
                {
                    for (const Session& session : cinema.sessionsOn(date))
                    {
                        printSession(session);
                        long long total = 0;
                        for (const Ticket& ticket : session.getSales()) total += ticket.getPriceKopecks();
                        std::cout << "  Продано: " << session.getSales().size() << ", выручка: "
                                  << total / 100 << ',' << std::setfill('0') << std::setw(2) << total % 100
                                  << std::setfill(' ') << " руб.; места: ";
                        if (session.getSales().empty()) std::cout << "нет";
                        for (const Ticket& ticket : session.getSales()) std::cout << ticket.getSeat() << ' ';
                        std::cout << '\n';
                    }
                }
                else std::cout << "Такого пункта меню нет.\n";
            }
            catch (const std::exception& error)
            {
                std::cout << "Ошибка: " << error.what() << '\n';
                if (std::cin.eof()) break;
                if (std::cin.fail())
                {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
