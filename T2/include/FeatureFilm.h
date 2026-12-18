#pragma once
#include "Film.h"

namespace miit::cinema
{
    /** @brief Художественный фильм. */
    class FeatureFilm : public Film
    {
    public:
        using Film::Film;
        std::string getType() const override;
    };
}
