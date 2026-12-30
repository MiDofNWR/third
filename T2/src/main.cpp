#include "Cinema.h"
#include <iostream>

/**
 * @brief Вывести найденные записи или сообщение об их отсутствии.
 * @param matches Описания найденных записей.
 */
void printMatches(const std::vector<std::string>& matches);

/**
 * @brief Точка входа: демонстрация каталога, расписания и продажи билетов.
 * @return Код успешного завершения: 0.
 */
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
        std::cout << cinema.getFilmDescription(i) << '\n';
    }
    std::cout << "\nСеансы в 14:00\n";
    printMatches(cinema.sessionsAt(today, "14:00"));
    std::cout << "\nФильмы в зале 1 сегодня\n";
    printMatches(cinema.filmsInHall(today, 1));
    std::cout << "\nФильмы в зале 2 сегодня\n";
    printMatches(cinema.filmsInHall(today, 2));
    std::string sessionTitle;
    int price = 0;
    if (cinema.getSessionPrice(101, sessionTitle, price))
        std::cout << "\nЦена билета на " << sessionTitle << ": " << price << " руб.\n";
    std::string description;
    if (cinema.getFilmDescription("Космическое путешествие", description)) std::cout << description << '\n';
    std::cout << "\nПродажа билета: " << (cinema.sellTicket(101, "Космическое путешествие") ? "успешно" : "невозможна") << '\n';
    std::cout << "\nПродажи по сеансам\n";
    printMatches(cinema.salesReport());
    return 0;
}


void printMatches(const std::vector<std::string>& matches) {
    if (matches.empty()) {
        std::cout << "  Совпадений нет\n";
        return;
    }
    for (std::size_t i = 0; i < matches.size(); ++i) std::cout << "  " << matches[i] << '\n';
}
