#include "TcpClient.h"

#include <iostream>
#include <winsock2.h>
#include "tcp/TcpSocketError.h"

TcpClient::TcpClient(const std::string &ip, const std::string &port) : TcpSocket(ip, port) {
  if (const int iResult = connect(*pmSocket, pmAddr->ai_addr, pmAddr->ai_addrlen); iResult == SOCKET_ERROR) {
    if (WSAGetLastError() == WSAEWOULDBLOCK) {
      fd_set writeSet;
      FD_ZERO(&writeSet);
      FD_SET(*pmSocket, &writeSet);

      timeval timeout{};
      timeout.tv_sec = 5; // timeout
      timeout.tv_usec = 0;

      if (const int sel = select(0, nullptr, &writeSet, nullptr, &timeout); sel > 0 && FD_ISSET(*pmSocket, &writeSet)) {
        std::cout << "Connected to the server\n";
      } else {
        throw TcpSocketError("connect");
      }
    } else {
      throw TcpSocketError("connect");
    }
  }
}

void TcpClient::pollMessages_(const std::function<void(const std::string &message)> &onMessage) const {
  while (mRunning) {
    if (const auto message = receiveMessage(); message.has_value()) {
      onMessage(message.value());
    }
  }
}

void TcpClient::pollMessages(const std::function<void(const std::string &message)> &onMessage) {
  if (!mRunning) {
    mRunning = true;
    pollingThread = std::make_unique<std::thread>([&] { pollMessages_(onMessage); });
  }
}

void TcpClient::disconnect() {
  if (mRunning) {
    mRunning = false;
    if (pollingThread->joinable()) {
      pollingThread->join();
    }
  }
}

TcpClient::~TcpClient() { disconnect(); }
