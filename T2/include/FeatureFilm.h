#pragma once
#include "Film.h"

namespace miit::cinema
{
    /** @brief Художественный фильм. */
    class FeatureFilm : public Film
    {
    public:
        /** @brief Использовать конструкторы базового класса Film. */
        using Film::Film;
        /** @brief Получить вид фильма. @return Строка «Художественный фильм». */
        std::string getType() const override;
    };
}
