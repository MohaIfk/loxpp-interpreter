#pragma once
#include "types.hpp"
#include <memory>
#include <vector>
#include "Environment.h"


class EnvironmentPool;

class EnvironmentHandler {
  Environment* obj = nullptr;
  EnvironmentPool* owner = nullptr;
public:
  EnvironmentHandler() = default;
  EnvironmentHandler(Environment* obj, EnvironmentPool* pool);
  ~EnvironmentHandler();

  Environment* operator->() const;
  Environment& operator*() const;
  [[nodiscard]] Environment* get() const;

  EnvironmentHandler(EnvironmentHandler&& h) noexcept;
  EnvironmentHandler& operator=(EnvironmentHandler&& h) noexcept;
  EnvironmentHandler(const EnvironmentHandler&) = delete;
  EnvironmentHandler& operator=(const EnvironmentHandler&) = delete;
};

class EnvironmentPool {
  std::vector<std::unique_ptr<Environment>> pool; // all objects
  std::vector<Environment*> free_list; // available objects
  uint64_t how_many = 0;
  uint64_t how_many_f = 0;
public:
  explicit EnvironmentPool(const size_t initial = 2) {
    for (size_t i = 0; i < initial; i++) {
      pool.push_back(std::make_unique<Environment>());
      free_list.push_back(pool.back().get());
    }
    how_many = initial;
    how_many_f = 0;
  }

  ~EnvironmentPool() {
    info();
  }

  void info() const {
    std::cout << "Env created: " << how_many << std::endl;
    std::cout << "Env freed: " << how_many_f << std::endl;
    std::cout << "Free: " << free_list.size() << std::endl;
    std::cout << "Pool: " << pool.size() << std::endl;
  }

  std::shared_ptr<EnvironmentHandler> acquire() {
    if (free_list.empty()) {
      pool.emplace_back(std::make_unique<Environment>());
      how_many++;
      auto obj = pool.back().get();
      obj->clear();
      return std::make_shared<EnvironmentHandler>(obj, this);
    }
    Environment* obj = free_list.back();
    free_list.pop_back();
    return std::make_shared<EnvironmentHandler>(obj, this);
  }

  size_t memoryUsage() const {
    size_t total = 0;
    for (size_t i = 0; i < pool.size(); i++) {
      total += pool[i]->memoryUsage();
    }
    return total;
  }

  void release(Environment* obj) {
    obj->clear();
    free_list.push_back(obj);
  }
};

inline EnvironmentHandler::EnvironmentHandler(Environment* obj, EnvironmentPool* pool) : obj(obj), owner(pool) {}
inline EnvironmentHandler::~EnvironmentHandler() { if (obj && owner) owner->release(obj); }

inline Environment* EnvironmentHandler::operator->() const { return obj; }
inline Environment& EnvironmentHandler::operator*() const { return *obj; }
[[nodiscard]] inline Environment* EnvironmentHandler::get() const { return obj; }

inline EnvironmentHandler::EnvironmentHandler(EnvironmentHandler&& h) noexcept : obj(h.obj), owner(h.owner) {
  h.obj = nullptr;
  h.owner = nullptr;
};

inline EnvironmentHandler& EnvironmentHandler::operator=(EnvironmentHandler&& h) noexcept {
  if (obj && owner) owner->release(obj);
  obj = h.obj; owner = h.owner;
  h.obj = nullptr; h.owner = nullptr;
  return *this;
};