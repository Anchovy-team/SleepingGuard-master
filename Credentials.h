#ifndef CREDENTIALS_H
#define CREDENTIALS_H

#include <QString>

class Credentials
{
public:
    Credentials();
    Credentials(QString name,  QString resource, QString username, QString encoded_password): name(name), resource(resource), username(username), encoded_password(encoded_password){}
    operator QString() const { return (name + " " + resource + " " + username + " " + encoded_password);}

    QString get_name() const { return name; }
    void set_name(QString name){ this->name = name; }

    QString get_resource() const { return resource; }
    void set_resource(QString resource) { this-> resource = resource; }

    QString get_username() const { return username; }
    void set_username(QString username) { this->username = username; }

    QString get_password() const { return encoded_password; }
    void set_password(QString encoded_password) { this->encoded_password = encoded_password; }
private:
    QString name;
    QString resource;
    QString username;
    QString encoded_password;
};

#endif // CREDENTIALS_H
