#include "sguardkeyservice.h"
#include <grpcpp/grpcpp.h>
#include "guard.grpc.pb.h"
#include <iostream>
SGuardKeyService::SGuardKeyService() {
    auto channel = grpc::CreateChannel(
        "127.0.0.1:50050",
        grpc::InsecureChannelCredentials()
        );

    stub = guard::GuardService::NewStub(channel);
}


bool SGuardKeyService::ping(){
    guard::pingRequest req;

    guard::pingReply res;
    grpc::ClientContext ctx;

    grpc::Status status = stub->ping(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "PING failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return false;
    }
    std::cout << "PING SUCCESS! = " << res.pong() << "\n";
    return true;
}

bool SGuardKeyService::login(std::string passphrase){
    guard::loginRequest req;

    guard::loginReply res;
    grpc::ClientContext ctx;

    req.set_passphrase(passphrase);

    grpc::Status status = this->stub->login(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "LOGIN failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return false;
    }
    std::cout << "LOGIN SUCCESS!\n";
    return true;
}

bool SGuardKeyService::add_keys(char key[32], char iv[16]){
    guard::addKeysRequest req;
    Empty res;
    grpc::ClientContext ctx;

    req.set_key(key, 32);
    req.set_iv(iv, 16);


    grpc::Status status = this->stub->add_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "ADD KEYS failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return false;
    }
    std::cout << "ADD KEYS SUCCESS!\n";
    return true;
}

std::pair<std::array<unsigned char, 32>, std::array<unsigned char, 16>> SGuardKeyService::get_keys(int i){
    guard::getKeysRequest req;
    guard::getKeysReply res;
    grpc::ClientContext ctx;

    req.set_i(i);

    std::array<unsigned char, 32> key;
    std::array<unsigned char, 16>iv;

    grpc::Status status = stub->get_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "GET KEYS  failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        throw "Error";
    }
    std::copy(res.key().begin(), res.key().end(), key.begin());
    std::copy(res.iv().begin(), res.iv().end(), iv.begin());
    std::cout << "GET KEYS SUCCESS!\n";

    return std::make_pair(key, iv);
}

bool SGuardKeyService::edit_keys(int i, char key[32], char iv[16]){
    guard::editKeysRequest req;
    Empty res;
    grpc::ClientContext ctx;
    req.set_i(4);
    req.set_key(key, 32);
    req.set_iv(iv, 16);


    grpc::Status status = stub->edit_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "EDIT KEYS failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return false;
    }

    std::cout << "EDIT KEYS SUCCESS!\n";
    return true;
}

bool SGuardKeyService::delete_keys(int i){
    guard::deleteKeysRequest req;
    Empty res;
    grpc::ClientContext ctx;
    req.set_i(i);


    grpc::Status status = stub->delete_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "DELETE KEYS failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return false;
    }
    std::cout << "DELETE KEYS SUCCESS!\n";
    return true;
}
