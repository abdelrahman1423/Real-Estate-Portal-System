#pragma once
#include <string>

class User {
private:
    int id;
    std::string username;
    std::string password;
    bool admin;
    bool suspended;

public:
    User(int id, const std::string& username, const std::string& password,
         bool admin = false);

    void setUsername(const std::string& user);
    void setPassword(const std::string& pass);
    void setSuspended(bool suspend);

    int getId() const;
    const std::string& getUsername() const;
    const std::string& getPassword() const;
    bool isAdmin() const;
    bool isSuspended() const;
};

inline User::User(int id, const std::string& username, const std::string& password, bool admin)
    : id(id), username(username), password(password), admin(admin), suspended(false) {}

inline void User::setUsername(const std::string& user) { username = user; }
inline void User::setPassword(const std::string& pass) { password = pass; }
inline void User::setSuspended(bool suspend) { suspended = suspend; }

inline int User::getId() const { return id; }
inline const std::string& User::getUsername() const { return username; }
inline const std::string& User::getPassword() const { return password; }
inline bool User::isAdmin() const { return admin; }
inline bool User::isSuspended() const { return suspended; }