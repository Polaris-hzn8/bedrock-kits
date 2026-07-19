/**
* @author: luochenhao
* @email: lch2022fox@163.com
* @time: Sun 28 Dec 2025 16:56:38 CST
* @brief: rpc服务调用端
**/

#include <string>
#include <iostream>

#include "user.pb.h"
#include "mdrpc_channel.h"
#include "mdrpc_application.h"

int main(int argc, char** argv) {
    // 框架初始化
    MdrpcApplication::Init(argc, argv);

    // 创建RPC通道
    MdrpcChannel channel("127.0.0.1", 8000);

    // 创建服务存根（stub）
    user_pkg::UserServiceRpc_Stub stub(&channel);

    // 构建登录请求
    user_pkg::LoginRequest login_request;
    login_request.set_uid(10001);
    login_request.set_password("123456");

    // 构建登录响应
    user_pkg::LoginResponse login_response;

    // 调用远程登录方法
    std::cout << "Calling remote Login method..." << std::endl;
    stub.Login(nullptr, &login_request, &login_response, nullptr);

    // 处理登录响应
    std::cout << "Login response received." << std::endl;
    std::cout << "Status code: " << login_response.status().code() << std::endl;
    std::cout << "Status message: " << login_response.status().message() << std::endl;
    if (login_response.status().code() == 0) {
        std::cout << "Login succeeded!" << std::endl;
        std::cout << "Session token: " << login_response.session_token() << std::endl;
    } else {
        std::cout << "Login failed!" << std::endl;
    }

    // 构建获取好友列表请求
    user_pkg::GetFriendListRequest friend_request;
    friend_request.set_uid(10001);
    friend_request.set_page(1);
    friend_request.set_page_size(10);

    // 构建获取好友列表响应
    user_pkg::GetFriendListResponse friend_response;

    // 调用远程获取好友列表方法
    std::cout << "\nCalling remote GetFriendList method..." << std::endl;
    stub.GetFriendList(nullptr, &friend_request, &friend_response, nullptr);

    // 处理获取好友列表响应
    std::cout << "GetFriendList response received." << std::endl;
    std::cout << "Status code: " << friend_response.status().code() << std::endl;
    std::cout << "Status message: " << friend_response.status().message() << std::endl;
    if (friend_response.status().code() == 0) {
        std::cout << "GetFriendList succeeded!" << std::endl;
        std::cout << "Friend count: " << friend_response.friends_size() << std::endl;
        for (int i = 0; i < friend_response.friends_size(); ++i) {
            const user_pkg::UserInfo& friend_info = friend_response.friends(i);
            std::cout << "Friend " << i+1 << ":" << std::endl;
            std::cout << "  ID: " << friend_info.id() << std::endl;
            std::cout << "  Name: " << friend_info.name() << std::endl;
            std::cout << "  Age: " << friend_info.age() << std::endl;
            std::cout << "  Sex: " << (friend_info.sex() == user_pkg::UserInfo_Sex_MALE ? "Male" : "Female") << std::endl;
        }
    } else {
        std::cout << "GetFriendList failed!" << std::endl;
    }

    return 0;
}