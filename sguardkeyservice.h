#ifndef SGUARDKEYSERVICE_H
#define SGUARDKEYSERVICE_H

#include <grpcpp/grpcpp.h>
#include "guard.grpc.pb.h"
#include <iostream>

using google::protobuf::Empty;

#include <string>
#include <array>

class SGuardKeyService
{
    std::unique_ptr<guard::GuardService::Stub> stub;
public:
    SGuardKeyService();

    bool ping();
    bool login(std::string passphrase);
    bool add_keys(char key[32], char iv[16]);
    std::pair<std::array<unsigned char, 32>, std::array<unsigned char, 16>> get_keys(int i);
    bool edit_keys(int i, char key[32], char iv[16]);
    bool delete_keys(int i);

};

#endif // SGUARDKEYSERVICE_H
