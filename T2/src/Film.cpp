#include "Film.h"
#include <stdexcept>
#include <utility>

namespace miit::cinema
{
    Film::Film(int id, std::string title, std::string description,
               std::vector<std::string> actors, std::vector<std::string> directors, int ageLimit)
        : id(id), title(std::move(title)), description(std::move(description)),
          actors(std::move(actors)), directors(std::move(directors)), ageLimit(ageLimit)
    {
        if (id <= 0 || this->title.empty() || ageLimit < 0 || ageLimit > 150)
            throw std::invalid_argument("Некорректные данные фильма.");
    }
    int Film::getId() const { return id; }
    const std::string& Film::getTitle() const { return title; }
    const std::string& Film::getDescription() const { return description; }
    const std::vector<std::string>& Film::getActors() const { return actors; }
    const std::vector<std::string>& Film::getDirectors() const { return directors; }
    int Film::getAgeLimit() const { return ageLimit; }
}
