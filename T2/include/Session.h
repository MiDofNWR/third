#pragma once
#include "Film.h"
#include <string>

/** @brief Сеанс фильма в определённом зале. */
class Session {
private:
    int number; ///< Уникальный номер сеанса.
    std::string filmTitle; ///< Название фильма.
    int ageLimit; ///< Возрастное ограничение фильма.
    std::string date; ///< Дата в формате ГГГГ-ММ-ДД.
    std::string time; ///< Время начала в формате ЧЧ:ММ.
    int hall; ///< Номер зала.
    int capacity; ///< Количество мест.
    int price; ///< Цена билета в рублях.
    int sold; ///< Количество проданных билетов.
public:
    /** @brief Создаёт сеанс и сохраняет сведения о фильме.
     * @param number Номер сеанса.
     * @param film Фильм.
     * @param date Дата в формате ГГГГ-ММ-ДД.
     * @param time Время начала в формате ЧЧ:ММ.
     * @param hall Номер зала.
     * @param capacity Количество мест.
     * @param price Цена билета в целых рублях. */
    Session(const int number, const Film& film, const std::string& date, const std::string& time,
const int hall, const int capacity, const int price);
    /** @brief Получить номер сеанса. @return Номер сеанса. */
    int getNumber() const;
    /** @brief Получить название фильма. @return Название фильма. */
    const std::string& getFilmTitle() const;
    /** @brief Возвращает возрастное ограничение фильма. @return Возрастное ограничение в годах. */
    int getAgeLimit() const;
    /** @brief Получить дату сеанса. @return Дата сеанса. */
    const std::string& getDate() const;
    /** @brief Получить время начала. @return Время начала. */
    const std::string& getTime() const;
    /** @brief Получить номер зала. @return Номер зала. */
    int getHall() const;
    /** @brief Возвращает цену билета в рублях. @return Цена в целых рублях. */
    int getPrice() const;
    /** @brief Возвращает количество проданных билетов. @return Число проданных билетов. */
    int getSold() const;
    /** @brief Возвращает количество свободных мест. @return Число свободных мест. */
    int getAvailable() const;
    /** @brief Продать билет при наличии места. @return true при продаже; иначе false. */
    bool sellTicket();
    /** @brief Возвращает описание сеанса с возрастным ограничением. @return Текст описания. */
    std::string description() const;
};
