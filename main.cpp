#include <cstddef>
#include <tuple>

template < class T >
struct BiTree {
  T val;
  BiTree< T > * left, * right, * parent;
};

template < class T >
struct BiTreeIt {
  BiTree< T > * curr;
};

enum class Direction {
  fall_left,
  parent
};

template < class T >
BiTree< T > * minimum(BiTree< T > * root)
{
  if (!root) {
    return root;
  }
  while (root->lt) {
    root = root->lt;
  }
  return root;
}

template < class T >
BiTree< T > * maximum(BiTree< T > * root)
{
  if (!root) {
    return root;
  }
  while (root->rt) {
    root = root->rt;
  }
  return root;
}

template < class T >
std::pair< size_t, BiTree< T > * > fallLeft(BiTree< T > * root)
{
  size_t path = 0;
  while (root->left) {
    root = root->left;
    ++path;
  }
  return {path, root};
}

template < class T >
std::pair< size_t, BiTree< T > * > parent(BiTree< T > * root)
{
  if (!root) {
    return {0, nullptr};
  }
  size_t path = 0;
  BiTree< T > parent = root->parent;
  while (parent && parent->left != root) {
    root = parent;
    parent = root->parent;
    ++path;
  }
  return {path, parent};
}

template < class T >
BiTreeIt< T > next(BiTreeIt< T > it)
{
  BiTree< T > * next = it.curr;
  if (next->rt) {
    next = next->rt;
    next = minimum(next);
  } else {
    BiTree< T > parent = next->parent;
    while (parent && parent->lt != next) {
      next = parent;
      parent = next->parent;
    }
    next = parent;
  }
  return {next};
}

template < class T >
BiTreeIt< T > prev(BiTreeIt< T > it)
{
  BiTree< T > * prev = it.curr;
  if (prev->lt) {
    prev = prev->lt;
    prev = maximum(prev);
  } else {
    BiTree< T > parent = prev->parent;
    while (parent && parent->rt != prev) {
      prev = parent;
      parent = prev->parent;
    }
    prev = parent;
  }
  return {prev};
}

template < class T >
std::tuple< Direction, size_t, BiTree< T >* > nextStruct(BiTree< T >* root)
{
  if (root->rt) {
    auto res = fallLeft(root->rt);
    return {Direction::fall_left, res.first, res.second};
  }
  auto res = parent(root);
  return {Direction::parent, res.first, res.second};
}


template< class T >
struct InclusionIt {
  std::pair< BiTree< T > *, BiTree< T > * > incl;
};

template< class T >
std::pair< BiTree< T > *, BiTree< T > * > inclusion(BiTree< T > * lhs, BiTree< T > * pattern)
{
  BiTree< T > * lhs_curr = fallLeft(lhs).second;
  while (lhs_curr) {
    auto result = isEqualStructStart(lhs_curr, fallLeft(pattern).second);
    if (!std::get< 1 >(result) && std::get< 2 >(result)) {
      BiTree< T > * last_lhs_next = std::get< 0 >(result);
      if (!last_lhs_next) {
        BiTree< T > * lhs_end = lhs;
        while (lhs_end->rt) {
          lhs_end = lhs_end->rt;
        }
        return {lhs_curr, lhs_end};
      }
      BiTree< T >* lhs_end = prev({last_lhs_next}).curr;
      return {lhs_curr, lhs_end};
    }
    lhs_curr = nextStruct(lhs_curr).second;
  }
  return {nullptr, nullptr};
}

template< class T >
std::tuple< BiTree< T > *, BiTree< T > *, bool > isEqualStructStart(BiTree< T > * lhs_start, BiTree< T > * rhs_start)
{
  auto ln = nextStruct(lhs_start);
  auto rn = nextStruct(rhs_start);
  while (std::get< 0 >(ln) == std::get< 0 >(rn) &&
      std::get< 1 >(ln) == std::get< 1 >(rn) &&
      std::get< 2 >(ln) && std::get< 2 >(rn)) {
    ln = nextStruct(std::get< 2 >(ln));
    rn = nextStruct(std::get< 2 >(rn));
  }
  bool dir = std::get< 0 >(ln) == std::get< 0 >(rn);
  return {std::get< 2 >(ln), std::get< 2 >(rn), dir};
}

template< class T >
InclusionIt< T > begin(BiTree< T > * lhs, BiTree< T > * pattern)
{
  return inclusion(lhs, pattern);
}

template< class T >
InclusionIt< T > next(InclusionIt< T > curr, BiTree< T > * pattern)
{
  BiTree< T > * lhs_curr = curr.incl.second;
  while (lhs_curr) {
    auto result = isEqualStructStart(lhs_curr, fallLeft(pattern).second);
    if (!std::get< 1 >(result) && std::get< 2 >(result)) {
      BiTree< T > * last_lhs_next = std::get< 0 >(result);
      if (!last_lhs_next) {
        BiTree< T > * lhs_end = curr.incl.second;
        while (lhs_end->rt) {
          lhs_end = lhs_end->rt;
        }
        return {lhs_curr, lhs_end};
      }
      BiTree< T > * lhs_end = prev({last_lhs_next}).curr;
      return {lhs_curr, lhs_end};
    }
    lhs_curr = nextStruct(lhs_curr).second;
  }
  return {nullptr, nullptr};
}

template< class T >
bool hasNext(InclusionIt< T > curr, BiTree< T > * pattern)
{
  return next(curr, pattern).incl.first;
}

int main()
{}
