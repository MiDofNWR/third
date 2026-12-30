#include "FeatureFilm.h"
FeatureFilm::FeatureFilm(const std::string& title, const std::string& plot,
                         const std::vector<std::string>& actors, const std::vector<std::string>& directors,
                         const int ageLimit, const std::string& genre)
    : Film(title, plot, actors, directors, ageLimit), genre(genre) {}
std::string FeatureFilm::description() const {
    return "Игровой фильм | " + commonDescription() + " | Жанр: " + genre;
}
