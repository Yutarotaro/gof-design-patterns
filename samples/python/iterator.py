class BinaryTree:
    def __init__(self, value, left=None, right=None):
        self.value, self.left, self.right = value, left, right

    def __iter__(self):                 # 中間順。ジェネレータで書ける
        if self.left:  yield from self.left
        yield self.value
        if self.right: yield from self.right

    def preorder(self):                 # 同じ構造に別の走査順を足せる
        yield self.value
        if self.left:  yield from self.left.preorder()
        if self.right: yield from self.right.preorder()

tree = BinaryTree(5, BinaryTree(3, BinaryTree(1)), BinaryTree(8))

print(list(tree))              # [1, 3, 5, 8]
print(list(tree.preorder()))   # [5, 3, 1, 8]
print(max(tree))               # 8 ─ 標準の関数がそのまま使える
