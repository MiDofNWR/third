#pragma once
#include "Session.h"
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace miit::cinema
{
    /** @brief Каталог фильмов и расписание кинотеатра. */
    class Cinema
    {
    private:
        std::vector<std::shared_ptr<const Film>> films;
        std::vector<Session> sessions;
    public:
        void addFilm(std::shared_ptr<const Film> film);
        void addSession(const Session& session);
        const std::vector<std::shared_ptr<const Film>>& getFilms() const;
        std::vector<std::reference_wrapper<const Session>> sessionsOn(const std::string& date) const;
        std::vector<std::reference_wrapper<const Session>> sessionsAt(const std::string& date, const std::string& time) const;
        const Film& findFilm(int id) const;
        const Session& findSession(int id) const;
        Ticket sellTicket(int sessionId, int seat, int customerAge);
    };
}
