#ifndef UTILITY_H
#define UTILITY_H

#include <qstring.h>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <cstring>

struct User {
    int id = -1;
    int vidas = 3;
    int puntos = 0;
    int tachados = 0;
    bool Bando = false; // false = racionalista / true = empirista
    char nombre[32] = "";

    User() = default;
};

// --- !!! Si en algun caso se actualiza la info de User, solamente borrar file y actualizar clase !!! ---
class UserManager {
public:
    QHash<int, User*> users;

    UserManager() {
        ensureFileExists();
        loadAll();
    }
    ~UserManager() {
        saveAll();
        // clean up pointers
        qDeleteAll(users);
        users.clear();
    }

    // --- Main Functions ---
    bool loadAll() {
        QFile f(filePath);
        if (!f.open(QIODevice::ReadOnly))
            return false;

        // clear existing
        qDeleteAll(users);
        users.clear();

        User u;
        while (f.read(reinterpret_cast<char*>(&u), sizeof(User)) == sizeof(User)) {
            User* ptr = new User(u);
            users.insert(ptr->id, ptr);
        }

        return true;
    }

    bool saveAll() const {
        QFile f(filePath);
        if (!f.open(QIODevice::WriteOnly))
            return false;

        for (User* u : users)
            f.write(reinterpret_cast<const char*>(u), sizeof(User));

        return true;
    }

    bool addUser(User* u) {
        ensureNullTerminated(u);
        if (!assignId(u))
            return false;

        users.insert(u->id, u);
        return appendUserToFile(u);
    }

    User* getUserById(int id) {
        return users.value(id, nullptr);
    }

    bool updateUser(User* u) const {
        QFile f(filePath);
        if (!f.open(QIODevice::ReadWrite))
            return false;

        qint64 offset = static_cast<qint64>(u->id) * sizeof(User);
        if (!f.seek(offset))
            return false;

        f.write(reinterpret_cast<const char*>(u), sizeof(User));
        return true;
    }

private:
    QString filePath = "C:/Users/oscar/Downloads/UserFiles/users.dat";

    void ensureFileExists() const {
        QFileInfo info(filePath);
        if (!info.exists()) {
            QFile f(filePath);
            f.open(QIODevice::WriteOnly); // creates empty file
            f.close();
        }
    }

    bool appendUserToFile(User* u) const {
        QFile f(filePath);
        if (!f.open(QIODevice::Append))
            return false;

        f.write(reinterpret_cast<const char*>(u), sizeof(User));
        return true;
    }

    bool assignId(User* u) const {
        QFile f(filePath);
        if (!f.open(QIODevice::ReadOnly))
            return false;

        qint64 size = f.size();
        u->id = static_cast<int>(size / sizeof(User));
        return true;
    }

    void ensureNullTerminated(User* u) const {
        u->nombre[sizeof(u->nombre) - 1] = '\0';
    }
};

#endif // UTILITY_H
