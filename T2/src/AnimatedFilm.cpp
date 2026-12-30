#include "AnimatedFilm.h"
AnimatedFilm::AnimatedFilm(const std::string& title, const std::string& plot,
                           const std::vector<std::string>& actors, const std::vector<std::string>& directors,
                           const int ageLimit, const std::string& animationType)
    : Film(title, plot, actors, directors, ageLimit), animationType(animationType) {}
std::string AnimatedFilm::description() const {
    return "Анимационный фильм | " + commonDescription() + " | Анимация: " + animationType;
}
