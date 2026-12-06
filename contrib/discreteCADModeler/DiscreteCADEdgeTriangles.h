// Gmsh Discrete CAD Modeler - Copyright (C) 2026 C. Geuzaine and J.-F. Remacle
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#ifndef DISCRETE_CAD_EDGE_TRIANGLES_H
#define DISCRETE_CAD_EDGE_TRIANGLES_H

#include <algorithm>
#include <array>
#include <cstddef>
#include <utility>
#include <vector>

// the triangles along each edge of a triangulation (the edges by their two
// nodes, the smaller first), in the order of the edges and of the triangles,
// as a std::map of them (iterated, found, indexed: no triangle for an edge
// not there), in flat arrays: the edges grouped by their smaller node
class DiscreteCADEdgeTriangles {
public:
  struct Triangles {
    const std::size_t *b = nullptr, *e = nullptr;
    std::size_t size() const { return e - b; }
    bool empty() const { return b == e; }
    std::size_t operator[](std::size_t i) const { return b[i]; }
    const std::size_t *begin() const { return b; }
    const std::size_t *end() const { return e; }
    operator std::vector<std::size_t>() const
    {
      return std::vector<std::size_t>(b, e);
    }
  };
  struct Entry {
    std::pair<int, int> first;
    Triangles second;
  };
  class iterator {
    const DiscreteCADEdgeTriangles *_t;
    std::size_t _i;
    Entry _e;
    void _set()
    {
      if(_i >= _t->_a.size()) return;
      _e.first = {_t->_a[_i], _t->_b[_i]};
      _e.second = _t->_triangles(_i);
    }

  public:
    iterator(const DiscreteCADEdgeTriangles *t, std::size_t i) : _t(t), _i(i) { _set(); }
    Entry &operator*() { return _e; }
    Entry *operator->() { return &_e; }
    iterator &operator++()
    {
      _i++;
      _set();
      return *this;
    }
    bool operator==(const iterator &o) const { return _i == o._i; }
    bool operator!=(const iterator &o) const { return _i != o._i; }
  };
  explicit DiscreteCADEdgeTriangles(const std::vector<std::array<int, 3> > &t)
  {
    for(auto &u : t)
      for(int v : u) _n = std::max(_n, v + 1);
    // (each triangle on its edges, by their smaller node, then sorted)
    std::vector<std::size_t> start(_n + 1, 0);
    for(auto &u : t)
      for(int k = 0; k < 3; k++) start[std::min(u[k], u[(k + 1) % 3]) + 1]++;
    for(int i = 0; i < _n; i++) start[i + 1] += start[i];
    std::vector<std::pair<int, std::size_t> > half(3 * t.size());
    std::vector<std::size_t> fill(start.begin(), start.end() - 1);
    for(std::size_t i = 0; i < t.size(); i++)
      for(int k = 0; k < 3; k++) {
        const int a = std::min(t[i][k], t[i][(k + 1) % 3]),
                  b = std::max(t[i][k], t[i][(k + 1) % 3]);
        half[fill[a]++] = {b, i};
      }
    _first.assign(_n + 1, 0);
    _a.reserve(3 * t.size() / 2 + 1);
    _b.reserve(3 * t.size() / 2 + 1);
    _start.reserve(3 * t.size() / 2 + 2);
    _tri.reserve(3 * t.size());
    for(int a = 0; a < _n; a++) {
      auto s = half.begin() + start[a], e = half.begin() + start[a + 1];
      std::sort(s, e);
      _first[a] = _a.size();
      for(auto it = s; it != e;) {
        _a.push_back(a);
        _b.push_back(it->first);
        _start.push_back(_tri.size());
        const int b = it->first;
        for(; it != e && it->first == b; ++it) _tri.push_back(it->second);
      }
    }
    _first[_n] = _a.size();
    _start.push_back(_tri.size());
  }
  iterator begin() const { return iterator(this, 0); }
  iterator end() const { return iterator(this, _a.size()); }
  std::size_t size() const { return _a.size(); }
  iterator find(const std::pair<int, int> &edge) const
  {
    return iterator(this, _index(edge));
  }
  // the index of an edge (its rank in the order of the edges), size() if it
  // is not there; the triangles along the edge of an index
  std::size_t index(const std::pair<int, int> &edge) const
  {
    return _index(edge);
  }
  Triangles at(std::size_t i) const { return _triangles(i); }
  Triangles operator[](const std::pair<int, int> &edge) const
  {
    const std::size_t i = _index(edge);
    return i < _a.size() ? _triangles(i) : Triangles();
  }

private:
  int _n = 0;
  std::vector<std::size_t> _first, _start, _tri;
  std::vector<int> _a, _b;
  Triangles _triangles(std::size_t i) const
  {
    Triangles r;
    r.b = _tri.data() + _start[i];
    r.e = _tri.data() + _start[i + 1];
    return r;
  }
  // (the index of an edge, the number of edges if it is not there)
  std::size_t _index(const std::pair<int, int> &edge) const
  {
    const int a = std::min(edge.first, edge.second),
              b = std::max(edge.first, edge.second);
    if(a < 0 || a >= _n) return _a.size();
    for(std::size_t i = _first[a]; i < _first[a + 1]; i++)
      if(_b[i] == b) return i;
    return _a.size();
  }
};

#endif
