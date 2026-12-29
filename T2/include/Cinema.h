#pragma once
#include "AnimatedFilm.h"
#include "FeatureFilm.h"
#include "Session.h"
#include <cstddef>
#include <string>
#include <vector>

/** @brief Каталог фильмов и расписание кинотеатра. */
class Cinema {
private:
    std::vector<FeatureFilm> featureFilms; ///< Игровые фильмы.
    std::vector<AnimatedFilm> animatedFilms; ///< Анимационные фильмы.
    std::vector<Session> sessions; ///< Зарегистрированные сеансы.
public:
    /** @brief Добавляет игровой фильм; одинаковые названия не допускаются. */
    bool addFilm(const FeatureFilm& film);
    /** @brief Добавляет анимационный фильм; одинаковые названия не допускаются. */
    bool addFilm(const AnimatedFilm& film);
    /** @brief Возвращает количество фильмов. */
    std::size_t getFilmCount() const;
    /** @brief Возвращает полиморфное описание фильма по индексу. */
    std::string getFilmDescription(std::size_t index) const;
    /** @brief Записывает описание фильма по названию; возвращает false, если фильм не найден. */
    bool getFilmDescription(const std::string& title, std::string& description) const;
    /** @brief Записывает название фильма и цену сеанса; возвращает false, если сеанс не найден. */
    bool getSessionPrice(int number, std::string& title, int& price) const;
    /** @brief Возвращает фильм по индексу как объект базового типа. */
    const Film& getFilm(std::size_t index) const;
    /** @brief Ищет фильм по точному названию; возвращает nullptr, если фильм не найден. */
    const Film* findFilm(const std::string& title) const;
    /**
     * @brief Добавляет сеанс зарегистрированного фильма.
     * @return false при неизвестном фильме, повторном номере или недопустимых числовых данных.
     */
    bool addSession(const Session& session);
    /** @brief Ищет сеанс по номеру; возвращает nullptr, если сеанс не найден. */
    const Session* findSession(int number) const;
    /** @brief Возвращает описания сеансов, начинающихся в указанную дату и время. */
    std::vector<std::string> sessionsAt(const std::string& date, const std::string& time) const;
    /** @brief Возвращает описания сеансов указанного зала за указанную дату. */
    std::vector<std::string> filmsInHall(const std::string& date, int hall) const;
    /** @brief Продаёт билет на сеанс указанного фильма; возвращает результат продажи. */
    bool sellTicket(int number, const std::string& title);
    /** @brief Возвращает отчёт о продажах для каждого сеанса. */
    std::vector<std::string> salesReport() const;
};
