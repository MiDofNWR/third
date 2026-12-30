#include "Session.h"
Session::Session(const int number, const Film& film, const std::string& date, const std::string& time,
                 const int hall, const int capacity, const int price)
    : number(number), filmTitle(film.getTitle()), ageLimit(film.getAgeLimit()), date(date), time(time),
      hall(hall), capacity(capacity), price(price), sold(0) {}
int Session::getNumber() const { return number; }
const std::string& Session::getFilmTitle() const { return filmTitle; }
int Session::getAgeLimit() const { return ageLimit; }
const std::string& Session::getDate() const { return date; }
const std::string& Session::getTime() const { return time; }
int Session::getHall() const { return hall; }
int Session::getPrice() const { return price; }
int Session::getSold() const { return sold; }
int Session::getAvailable() const { return capacity - sold; }
bool Session::sellTicket() {
    if (sold >= capacity) return false;
    ++sold;
    return true;
}
std::string Session::description() const {
    return "Сеанс № " + std::to_string(number) + " | " + filmTitle + " | " + date + " " + time
        + " | Зал: " + std::to_string(hall) + " | Возраст: " + std::to_string(ageLimit)
        + "+ | Цена: " + std::to_string(price) + " руб. | Свободно: " + std::to_string(getAvailable());
}
