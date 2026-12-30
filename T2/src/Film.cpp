#include "Film.h"
#include <cstddef>

Film::Film(const std::string& title, const std::string& plot,
           const std::vector<std::string>& actors, const std::vector<std::string>& directors, const int ageLimit)
    : title(title), plot(plot), actors(actors), directors(directors), ageLimit(ageLimit) {}
Film::~Film() = default;
const std::string& Film::getTitle() const { return title; }
int Film::getAgeLimit() const { return ageLimit; }
std::string Film::polymorphicDescription() const { return description(); }
std::string Film::commonDescription() const {
    std::string actorNames;
    std::string directorNames;
    for (std::size_t i = 0; i < actors.size(); ++i) {
        if (!actorNames.empty()) actorNames += ", ";
        actorNames += actors[i];
    }
    for (std::size_t i = 0; i < directors.size(); ++i) {
        if (!directorNames.empty()) directorNames += ", ";
        directorNames += directors[i];
    }
    return title + " | Содержание: " + plot + " | Актёры: " + actorNames
        + " | Режиссёры: " + directorNames + " | Возраст: " + std::to_string(ageLimit) + "+";
}
