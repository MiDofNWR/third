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
    /**
     * @brief Создаёт сеанс и сохраняет сведения о фильме.
     * @param number Номер сеанса.
     * @param film Фильм.
     * @param date Дата в формате ГГГГ-ММ-ДД.
     * @param time Время начала в формате ЧЧ:ММ.
     * @param hall Номер зала.
     * @param capacity Количество мест.
     * @param price Цена билета в целых рублях.
     */
    Session(int number, const Film& film, const std::string& date, const std::string& time,
            int hall, int capacity, int price);
    /** @brief Возвращает номер сеанса. */
    int getNumber() const;
    /** @brief Возвращает название фильма. */
    const std::string& getFilmTitle() const;
    /** @brief Возвращает возрастное ограничение фильма. */
    int getAgeLimit() const;
    /** @brief Возвращает дату сеанса. */
    const std::string& getDate() const;
    /** @brief Возвращает время начала. */
    const std::string& getTime() const;
    /** @brief Возвращает номер зала. */
    int getHall() const;
    /** @brief Возвращает цену билета в рублях. */
    int getPrice() const;
    /** @brief Возвращает количество проданных билетов. */
    int getSold() const;
    /** @brief Возвращает количество свободных мест. */
    int getAvailable() const;
    /** @brief Продаёт билет при наличии места; возвращает результат продажи. */
    bool sellTicket();
    /** @brief Возвращает описание сеанса с возрастным ограничением. */
    std::string description() const;
};
