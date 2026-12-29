#include "Cinema.h"

bool Cinema::addFilm(const FeatureFilm& film) {
    if (findFilm(film.getTitle()) != -1 || film.getAgeLimit() < 0) return false;
    featureFilms.push_back(film);
    return true;
}
bool Cinema::addFilm(const AnimatedFilm& film) {
    if (findFilm(film.getTitle()) != -1 || film.getAgeLimit() < 0) return false;
    animatedFilms.push_back(film);
    return true;
}
std::size_t Cinema::getFilmCount() const { return featureFilms.size() + animatedFilms.size(); }
std::string Cinema::getFilmDescription(std::size_t index) const {
    return getFilm(index).description();
}
bool Cinema::getFilmDescription(const std::string& title, std::string& description) const {
    const std::ptrdiff_t index = findFilm(title);
    if (index == -1) return false;
    description = getFilm(static_cast<std::size_t>(index)).description();
    return true;
}
bool Cinema::getSessionPrice(int number, std::string& title, int& price) const {
    const std::ptrdiff_t index = findSession(number);
    if (index == -1) return false;
    const Session& session = sessions[static_cast<std::size_t>(index)];
    title = session.getFilmTitle();
    price = session.getPrice();
    return true;
}
const Film& Cinema::getFilm(std::size_t index) const {
    if (index < featureFilms.size()) return featureFilms[index];
    return animatedFilms.at(index - featureFilms.size());
}
std::ptrdiff_t Cinema::findFilm(const std::string& title) const {
    for (std::size_t i = 0; i < getFilmCount(); ++i) {
        const Film& film = getFilm(i);
        if (film.getTitle() == title) return static_cast<std::ptrdiff_t>(i);
    }
    return -1;
}
bool Cinema::addSession(const Session& session) {
    const std::ptrdiff_t filmIndex = findFilm(session.getFilmTitle());
    if (filmIndex == -1 || findSession(session.getNumber()) != -1 || session.getNumber() <= 0
        || session.getHall() <= 0 || session.getAvailable() <= 0 || session.getPrice() < 0
        || session.getSold() != 0 || getFilm(static_cast<std::size_t>(filmIndex)).getAgeLimit() != session.getAgeLimit()) return false;
    sessions.push_back(session);
    return true;
}
std::ptrdiff_t Cinema::findSession(int number) const {
    for (std::size_t i = 0; i < sessions.size(); ++i) {
        if (sessions[i].getNumber() == number) return static_cast<std::ptrdiff_t>(i);
    }
    return -1;
}
std::vector<std::string> Cinema::sessionsAt(const std::string& date, const std::string& time) const {
    std::vector<std::string> matches;
    for (std::size_t i = 0; i < sessions.size(); ++i) {
        if (sessions[i].getDate() == date && sessions[i].getTime() == time)
            matches.push_back(sessions[i].description());
    }
    return matches;
}
std::vector<std::string> Cinema::filmsInHall(const std::string& date, int hall) const {
    std::vector<std::string> matches;
    for (std::size_t i = 0; i < sessions.size(); ++i) {
        if (sessions[i].getDate() == date && sessions[i].getHall() == hall)
            matches.push_back(sessions[i].description());
    }
    return matches;
}
bool Cinema::sellTicket(int number, const std::string& title) {
    for (std::size_t i = 0; i < sessions.size(); ++i) {
        if (sessions[i].getNumber() == number && sessions[i].getFilmTitle() == title)
            return sessions[i].sellTicket();
    }
    return false;
}
std::vector<std::string> Cinema::salesReport() const {
    std::vector<std::string> report;
    for (std::size_t i = 0; i < sessions.size(); ++i) {
        report.push_back(sessions[i].description() + " | Продано: " + std::to_string(sessions[i].getSold())
            + " | Выручка: " + std::to_string(static_cast<long long>(sessions[i].getSold()) * sessions[i].getPrice()) + " руб.");
    }
    return report;
}
