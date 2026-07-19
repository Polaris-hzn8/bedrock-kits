/**
* @author: luochenhao
* @email: lch2022fox@163.com
* @time: Sun 28 Dec 2025 16:57:46 CST
* @brief: 框架提供的负责调用rpc服务的网络对象类实现
**/

#include <string>
#include <thread>
#include <chrono>
#include <iostream>
#include <functional>
#include <google/protobuf/stubs/callback.h>
#include "mdrpc_channel.h"
#include "mdrpc_application.h"
#include "rpcheader.pb.h"

MdrpcChannel::MdrpcChannel(const std::string& ip, uint16_t port) 
    : _server_addr(ip, port), _response(nullptr) {
    // 创建TcpClient对象
    _client = std::make_unique<muduo::net::TcpClient>(&_event_loop, _server_addr, "MdrpcChannel");
    // 绑定消息回调
    _client->setMessageCallback(std::bind(&MdrpcChannel::OnMessage, this, 
                                          std::placeholders::_1, 
                                          std::placeholders::_2, 
                                          std::placeholders::_3));
    // 连接到服务端
    _client->connect();
    // 启动事件循环（非阻塞）
    std::thread t([this]() {
        _event_loop.loop();
    });
    t.detach();
}

MdrpcChannel::~MdrpcChannel() {
    _event_loop.quit();
}

void MdrpcChannel::CallMethod(const google::protobuf::MethodDescriptor* method,
                              google::protobuf::RpcController* controller,
                              const google::protobuf::Message* request,
                              google::protobuf::Message* response,
                              google::protobuf::Closure* done) {
    // 获取服务名称和方法名称
    const google::protobuf::ServiceDescriptor* service_desc = method->service();
    std::string service_name = service_desc->name();
    std::string method_name = method->name();
    
    // 发送请求到服务端
    _response = response;
    SendRequest(service_name, method_name, request, response);
    
    // 等待响应（简单实现，实际应用中可以使用条件变量等机制）
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // 执行回调（如果有）
    if (done) {
        done->Run();
    }
}

void MdrpcChannel::SendRequest(const std::string& service_name, const std::string& method_name, const google::protobuf::Message* request, google::protobuf::Message* response) {
    // 序列化请求参数
    std::string args_data;
    if (!request->SerializeToString(&args_data)) {
        std::cerr << "Failed to serialize request message." << std::endl;
        return;
    }
    
    // 构建RPC请求头
    mdrpc_pkg::RpcHeader rpc_header;
    rpc_header.set_service_name(service_name);
    rpc_header.set_method_name(method_name);
    rpc_header.set_args_size(args_data.size());
    
    // 序列化RPC请求头
    std::string header_data;
    if (!rpc_header.SerializeToString(&header_data)) {
        std::cerr << "Failed to serialize RpcHeader." << std::endl;
        return;
    }
    
    // 构建完整的RPC请求
    uint32_t header_size = header_data.size();
    std::string request_str;
    request_str.append((char*)&header_size, 4); // header_size
    request_str.append(header_data); // header_data
    request_str.append(args_data); // args_data
    
    // 发送请求到服务端
    if (_client->connection()) {
        _client->connection()->send(request_str);
        std::cout << "Sent RPC request for service: " << service_name 
                  << ", method: " << method_name 
                  << ", args_size: " << args_data.size() << std::endl;
    } else {
        std::cerr << "Connection not established." << std::endl;
    }
}

void MdrpcChannel::OnMessage(const muduo::net::TcpConnectionPtr& conn, muduo::net::Buffer* buffer, muduo::Timestamp receive_time) {
    // 保存连接
    _conn = conn;
    
    // 读取响应数据
    std::string response_str = buffer->retrieveAllAsString();
    
    // 反序列化响应消息
    if (_response) {
        if (!_response->ParseFromString(response_str)) {
            std::cerr << "Failed to parse response message." << std::endl;
        } else {
            std::cout << "Received RPC response." << std::endl;
        }
    }
    
    // 关闭连接
    conn->shutdown();
}