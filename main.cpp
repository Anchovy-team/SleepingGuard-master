#include "mainwindow.h"

#include <QApplication>

#include <grpcpp/grpcpp.h>
#include "guard.grpc.pb.h"
#include <iostream>

using google::protobuf::Empty;

std::unique_ptr<guard::GuardService::Stub> stub;

void ping(){
    guard::pingRequest req;

    guard::pingReply res;
    grpc::ClientContext ctx;

    grpc::Status status = stub->ping(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "PING failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return ;
    }
    std::cout << "PING SUCCESS! = " << res.pong() << "\n";
}

void login(){
    guard::loginRequest req;

    guard::loginReply res;
    grpc::ClientContext ctx;

    req.set_passphrase("tungtung");

    grpc::Status status = stub->login(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "LOGIN failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return ;
    }
    std::cout << "LOGIN SUCCESS!\n";
}

void add_keys(){
    guard::addKeysRequest req;
    Empty res;
    grpc::ClientContext ctx;
    char iv[16] = {'4','4','4','4',
                   '4','4','4','4',
                   '4','4','4','4',
                   '4','4','4','4'};
    char key[32] = {
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4'};

    req.set_key(key, sizeof(key));
    req.set_iv(iv, sizeof(iv));


    grpc::Status status = stub->add_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "ADD KEYS failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return;
    }
    std::cout << "ADD KEYS SUCCESS!\n";
}

void get_keys(){
    guard::getKeysRequest req;
    guard::getKeysReply res;
    grpc::ClientContext ctx;

    req.set_i(0);

    unsigned char key[32];
    unsigned char iv[16];

    grpc::Status status = stub->get_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "GET KEYS  failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return ;
    }
    std::copy(res.key().begin(), res.key().end(), key);
    std::copy(res.iv().begin(), res.iv().end(), iv);

    std::cout.write(reinterpret_cast<const char*>(key), 32);
    std::cout<<std::endl;
    std::cout.write(reinterpret_cast<const char*>(iv), 16);
    std::cout<<std::endl;

    std::cout << "GET KEYS SUCCESS!\n";
}

void edit_keys(){
    guard::editKeysRequest req;
    Empty res;
    grpc::ClientContext ctx;
    char iv[16] = {'5','4','4','4',
                   '4','4','4','4',
                   '4','4','4','4',
                   '4','4','4','5'};
    char key[32] = {
                    '5','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','4',
                    '4','4','4','5'};
    req.set_i(4);
    req.set_key(key, sizeof(key));
    req.set_iv(iv, sizeof(iv));


    grpc::Status status = stub->edit_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "EDIT KEYS failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return ;
    }

    std::cout << "EDIT KEYS SUCCESS!\n";
}

void delete_keys(){
    guard::deleteKeysRequest req;
    Empty res;
    grpc::ClientContext ctx;
    req.set_i(4);


    grpc::Status status = stub->delete_keys(&ctx, req, &res);

    if (!status.ok()) {
        std::cerr << "DELETE KEYS failed: "
                  << status.error_code() << " - "
                  << status.error_message() << "\n";
        return ;
    }
    std::cout << "DELETE KEYS SUCCESS!\n";
}

int main2() {
    auto channel = grpc::CreateChannel(
        "127.0.0.1:50051",
        grpc::InsecureChannelCredentials()
        );

    stub = guard::GuardService::NewStub(channel);
    ping();
    login();
    add_keys();
    get_keys();
    edit_keys();
    delete_keys();
    return 0;
}


int main(int argc, char *argv[])
{
    main2();
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}

