#pragma once
#include "types.hpp"
#include <memory>
#include <vector>

#include "Environment.h"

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

  class EnvironmentHandler {
    Environment* obj = nullptr;
    EnvironmentPool* owner = nullptr;
  public:
    EnvironmentHandler() = default;
    EnvironmentHandler(Environment* obj, EnvironmentPool* pool) : obj(obj), owner(pool) {}
    ~EnvironmentHandler() { if (obj && owner) owner->release(obj); }

    Environment* operator->() const { return obj; }
    Environment& operator*() const { return *obj; }
    [[nodiscard]] Environment* get() const { return obj; }

    EnvironmentHandler(EnvironmentHandler&& h) noexcept : obj(h.obj), owner(h.owner) {
      h.obj = nullptr;
      h.owner = nullptr;
    };
    EnvironmentHandler& operator=(EnvironmentHandler&& h) noexcept {
      if (obj && owner) owner->release(obj);
      obj = h.obj; owner = h.owner;
      h.obj = nullptr; h.owner = nullptr;
      return *this;
    }
    EnvironmentHandler(const EnvironmentHandler&) = delete;
    EnvironmentHandler& operator=(const EnvironmentHandler&) = delete;
  };

  EnvironmentHandler acquire() {
    if (free_list.empty()) {
      pool.emplace_back(std::make_unique<Environment>());
      how_many++;
      auto obj = pool.back().get();
      obj->clear();
      return {obj, this};
    }
    Environment* obj = free_list.back();
    free_list.pop_back();
    obj->clear();
    return {obj, this};
  }

  void release(Environment* obj) {
    free_list.push_back(obj);
  }
};
