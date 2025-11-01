#pragma once

#include <functional>
#include <thread>


#include "tcp/TcpSocket.h"

class TcpClient final : public TcpSocket {
public:
  TcpClient(const std::string& ip, const std::string& port);
  ~TcpClient() override;

  void pollMessages(const std::function<void(const std::string& message)>& onMessage);
  void disconnect();

private:
  std::unique_ptr<std::thread> pollingThread = nullptr;

  void pollMessages_(const std::function<void(const std::string& message)>& onMessage) const;
};
