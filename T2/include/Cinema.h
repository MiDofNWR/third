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
    /** @brief Добавляет игровой фильм.
     * @param film Фильм.
     * @return false при повторном названии или отрицательном возрасте, иначе true. */
    bool addFilm(const FeatureFilm& film);
    /** @brief Добавляет анимационный фильм.
     * @param film Фильм.
     * @return false при повторном названии или отрицательном возрасте, иначе true. */
    bool addFilm(const AnimatedFilm& film);
    /** @brief Получить число фильмов. @return Количество фильмов. */
    std::size_t getFilmCount() const;
    /** @brief Формирует полиморфное описание фильма.
     * @param index Индекс в каталоге.
     * @return Описание фильма.
     * @throw std::out_of_range Если индекс вне каталога. */
    std::string getFilmDescription(std::size_t index) const;
    /** @brief Получает описание по названию.
     * @param title Точное название.
     * @param description Описание; не изменяется, если фильм не найден.
     * @return true, если фильм найден. */
    bool getFilmDescription(const std::string& title, std::string& description) const;
    /** @brief Получает название фильма и цену сеанса.
     * @param number Номер сеанса.
     * @param title Название; не изменяется, если сеанс не найден.
     * @param price Цена в целых рублях; не изменяется, если сеанс не найден.
     * @return true, если сеанс найден. */
    bool getSessionPrice(int number, std::string& title, int& price) const;
    /** @brief Получает фильм по индексу.
     * @param index Индекс в каталоге.
     * @return Ссылка на существующий объект наследника Film в каталоге; добавление фильмов может сделать её недействительной.
     * @throw std::out_of_range Если индекс вне каталога. */
    const Film& getFilm(std::size_t index) const;
    /** @brief Ищет фильм.
     * @param title Точное название.
     * @return Индекс в каталоге или -1, если фильм не найден. */
    std::ptrdiff_t findFilm(const std::string& title) const;
    /** @brief Добавляет сеанс зарегистрированного фильма.
     * @param session Сеанс.
     * @return false, если фильм не найден, возраст не совпадает, номер повторяется, номер или зал неположителен, свободных мест нет, цена отрицательна или билеты уже проданы; иначе true. */
    bool addSession(const Session& session);
    /** @brief Ищет сеанс.
     * @param number Номер сеанса.
     * @return Индекс сеанса или -1, если он не найден. */
    std::ptrdiff_t findSession(int number) const;
    /** @brief Ищет сеансы по времени начала.
     * @param date Дата в формате ГГГГ-ММ-ДД.
     * @param time Время в формате ЧЧ:ММ.
     * @return Описания совпавших сеансов. */
    std::vector<std::string> sessionsAt(const std::string& date, const std::string& time) const;
    /** @brief Ищет сеансы в зале за дату.
     * @param date Дата в формате ГГГГ-ММ-ДД.
     * @param hall Номер зала.
     * @return Описания совпавших сеансов. */
    std::vector<std::string> filmsInHall(const std::string& date, int hall) const;
    /** @brief Продаёт билет на сеанс фильма.
     * @param number Номер сеанса.
     * @param title Точное название фильма.
     * @return true при продаже; false, если сеанс или фильм не совпадает либо мест нет. */
    bool sellTicket(int number, const std::string& title);
    /** @brief Возвращает отчёт о продажах для каждого сеанса. @return Описания сеансов с числом продаж и выручкой в рублях. */
    std::vector<std::string> salesReport() const;
};
