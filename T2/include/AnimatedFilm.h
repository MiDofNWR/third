#pragma once
#include "Film.h"

namespace miit::cinema
{
    /** @brief Анимационный фильм. */
    class AnimatedFilm : public Film
    {
    public:
        using Film::Film;
        std::string getType() const override;
    };
}
