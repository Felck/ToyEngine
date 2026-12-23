export module TE:Allocator;

import std;

import VMA;

import :Device;

export namespace TE {

class Allocator {
 public:
  Allocator(Device& device);
  ~Allocator();

  VmaAllocator getAllocator() const { return allocator; }

 private:
  VmaAllocator allocator;
};

}  // namespace TE