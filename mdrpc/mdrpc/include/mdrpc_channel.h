/**
* @author: luochenhao
* @email: lch2022fox@163.com
* @time: Sun 28 Dec 2025 16:57:46 CST
* @brief: 框架提供的负责调用rpc服务的网络对象类
**/

#pragma once

#include <memory>
#include <muduo/net/TcpClient.h>
#include <muduo/net/EventLoop.h>
#include <google/protobuf/service.h>
#include <google/protobuf/message.h>

class MdrpcChannel : public google::protobuf::RpcChannel {
public:
    // 初始化客户端通道，连接到服务端
    MdrpcChannel(const std::string& ip, uint16_t port);
    ~MdrpcChannel();

    // 实现基类的虚函数，用于调用远程RPC方法
    void CallMethod(const google::protobuf::MethodDescriptor* method,
                   google::protobuf::RpcController* controller,
                   const google::protobuf::Message* request,
                   google::protobuf::Message* response,
                   google::protobuf::Closure* done) override;

private:
    // 发送请求到服务端
    void SendRequest(const std::string& service_name, const std::string& method_name, const google::protobuf::Message* request, google::protobuf::Message* response);
    // 处理服务端的响应
    void OnMessage(const muduo::net::TcpConnectionPtr& conn, muduo::net::Buffer* buffer, muduo::Timestamp receive_time);

private:
    // muduo网络库的TcpClient对象
    std::unique_ptr<muduo::net::TcpClient> _client;
    // 事件循环
    muduo::net::EventLoop _event_loop;
    // 服务端地址
    muduo::net::InetAddress _server_addr;
    // 响应消息
    google::protobuf::Message* _response;
    // 服务端连接
    muduo::net::TcpConnectionPtr _conn;
};