#include "Cinema.h"
#include <iostream>

/** @brief Выводит список найденных записей. */
void printMatches(const std::vector<std::string>& matches) {
    if (matches.empty()) {
        std::cout << "  Совпадений нет\n";
        return;
    }
    for (std::size_t i = 0; i < matches.size(); ++i) std::cout << "  " << matches[i] << '\n';
}

/** @brief Демонстрация каталога, расписания и продажи билетов. */
int main() {
    const FeatureFilm film("Космическое путешествие", "Экспедиция исследует далёкую планету.",
                           {"Иван Орлов", "Анна Миронова"}, {"Мария Соколова"}, 12, "Фантастика");
    const AnimatedFilm cartoon("Лесные друзья", "Друзья спасают свой лес.",
                               {"Елена Смирнова"}, {"Олег Петров"}, 0, "Рисованная");
    Cinema cinema;
    cinema.addFilm(film);
    cinema.addFilm(cartoon);
    const std::string today = "2026-12-18";
    cinema.addSession(Session(101, film, today, "14:00", 1, 100, 350));
    cinema.addSession(Session(102, cartoon, today, "14:00", 2, 80, 250));
    cinema.addSession(Session(103, film, today, "18:00", 1, 100, 400));

    std::cout << "Фильмы кинотеатра\n";
    for (std::size_t i = 0; i < cinema.getFilmCount(); ++i) {
        const Film& current = cinema.getFilm(i);
        std::cout << current.description() << '\n';
    }
    std::cout << "\nСеансы в 14:00\n";
    printMatches(cinema.sessionsAt(today, "14:00"));
    std::cout << "\nФильмы в зале 1 сегодня\n";
    printMatches(cinema.filmsInHall(today, 1));
    std::cout << "\nФильмы в зале 2 сегодня\n";
    printMatches(cinema.filmsInHall(today, 2));
    const Session* session = cinema.findSession(101);
    if (session != nullptr) std::cout << "\nЦена билета на " << session->getFilmTitle() << ": " << session->getPrice() << " руб.\n";
    const Film* found = cinema.findFilm("Космическое путешествие");
    if (found != nullptr) std::cout << found->description() << '\n';
    std::cout << "\nПродажа билета: " << (cinema.sellTicket(101, "Космическое путешествие") ? "успешно" : "невозможна") << '\n';
    std::cout << "\nПродажи по сеансам\n";
    printMatches(cinema.salesReport());
    return 0;
}
