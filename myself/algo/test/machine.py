"""测试机本体. 零依赖. 提供:
- LeetCode 函数模式:  TestMachine.test(你的函数)          = 正确性对拍
                        TestMachine.benchmark/复杂度       = 性能/复杂度
- ACM 赛制 IO 模式:    TestMachine.io_test(你的solve)       = stdin→stdout 对拍
支持数据类型: int/float(tol)/bool/str/嵌套list/dict/ListNode/TreeNode(与list自动等价).
"""
import io
import sys
import time
from collections import deque

# 复杂度"翻倍比值法"默认测试的输入规模
DEFAULT_SIZES = [2 ** k for k in range(5, 13)]   # 32 ... 4096


# =====================================================================
# LeetCode 数据结构 (链表 / 二叉树)
# =====================================================================
class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


def to_list_node(vals):
    """[1,2,3] -> ListNode(1)->(2)->(3). 空 list -> None."""
    head = None
    for v in reversed(vals or []):
        head = ListNode(v, head)
    return head


def to_tree(vals):
    """LeetCode 层序 list(含 None 占位) -> TreeNode. 如 [1,2,3,None,None,4,5]."""
    if not vals:
        return None
    vals = list(vals)
    root = TreeNode(vals[0])
    q = deque([root])
    i = 1
    while q and i < len(vals):
        node = q.popleft()
        if i < len(vals) and vals[i] is not None:
            node.left = TreeNode(vals[i]); q.append(node.left)
        i += 1
        if i < len(vals) and vals[i] is not None:
            node.right = TreeNode(vals[i]); q.append(node.right)
        i += 1
    return root


def _node_to_list(head):
    out = []
    while head is not None:
        out.append(head.val)
        head = head.next
    return out


def _tree_to_level(root):
    """TreeNode -> 层序 list(去掉尾部多余 None)."""
    if root is None:
        return []
    out, q = [], deque([root])
    while q:
        node = q.popleft()
        if node is None:
            out.append(None)
        else:
            out.append(node.val)
            q.append(node.left)
            q.append(node.right)
    while out and out[-1] is None:
        out.pop()
    return out


# =====================================================================
# 结构等价比较: 处理 ListNode/TreeNode 与 list 的互相转化 + 嵌套
# =====================================================================
def equals(a, b, tol=None):
    """通用等价比较. 支持标量/嵌套list/dict/LinkedList/TreeNode."""
    if isinstance(a, ListNode):
        a = _node_to_list(a)
    if isinstance(b, ListNode):
        b = _node_to_list(b)
    if isinstance(a, TreeNode):
        a = _tree_to_level(a)
    if isinstance(b, TreeNode):
        b = _tree_to_level(b)

    # None 与空 list/tuple 等价(空链表/空树结果序列化就是 [])
    if a is None or b is None:
        return (a is None or (isinstance(a, (list, tuple)) and not a)) and \
               (b is None or (isinstance(b, (list, tuple)) and not b))

    if isinstance(a, (list, tuple)) and isinstance(b, (list, tuple)):
        if len(a) != len(b):
            return False
        return all(equals(x, y, tol) for x, y in zip(a, b))
    if isinstance(a, dict) and isinstance(b, dict):
        if a.keys() != b.keys():
            return False
        return all(equals(a[k], b[k], tol) for k in a)
    if tol is not None and isinstance(a, (int, float)) and isinstance(b, (int, float)):
        return abs(a - b) <= tol
    try:
        return a == b
    except Exception:
        return a is b


# =====================================================================
# 测试机
# =====================================================================
class TestMachine:
    def __init__(self):
        self.cases = []          # 函数模式: [(inputs_dict, expected)]

    # ---------- 函数模式: 加样例 ----------
    def add(self, expected, **inputs):
        self.cases.append((dict(inputs), expected))
        return self

    case = add                   # 别名

    # ---------- 函数模式: 正确性对拍 ----------
    def test(self, fn, tol=None, verbose=True, gen=None, sizes=None):
        """正确性对拍 + 用时; 若传 gen, 再测复杂度(翻倍比值法)."""
        total, passed, fails = len(self.cases), 0, []
        t_total = 0.0
        for inputs, expected in self.cases:
            t0 = time.perf_counter()
            got = fn(**inputs)
            t_total += time.perf_counter() - t0
            if equals(expected, got, tol):
                passed += 1
            else:
                fails.append((inputs, expected, got))
        if verbose:
            ms = t_total * 1000
            print(f"正确性: {passed}/{total} 通过   用时 {ms:.3f} ms / {total} 例 (平均 {ms / max(total, 1):.3f} ms/例)")
            for inputs, exp, got in fails:
                print(f"  [FAIL] 输入={inputs}")
                print(f"          期望={exp!r}  实得={got!r}")
            if gen is not None:
                print("\n--- 复杂度 (翻倍比值法) ---")
                self.benchmark(fn, gen, sizes or DEFAULT_SIZES)
        return passed == total

    # ---------- 函数模式: 性能/复杂度(翻倍比值, 无需装库) ----------
    def benchmark(self, fn, gen, sizes, repeat=5):
        rows, prev = [], None
        for n in sizes:
            t = self._timed(fn, gen(n), repeat)
            ratio = (t / prev) if prev else float('nan')
            rows.append((n, t, ratio))
            prev = t
        print(f"{'n':>8} {'time(ms)':>12} {'时间比值':>10}")
        for n, t, ratio in rows:
            print(f"{n:>8} {t * 1e3:>12.3f} {ratio:>10.2f}")
        last = rows[-1][2]
        guess = ("O(log n) 或 O(1)" if last <= 1.3 else
                 "O(n) 或 O(n log n)" if last <= 2.6 else
                 "O(n^2)" if last <= 5.2 else "更高阶")
        print(f"   => 按最后一个比值 {last:.2f} 粗判: {guess}")
        return rows

    def _timed(self, fn, data, repeat):
        best = None
        for _ in range(repeat):
            t0 = time.perf_counter()
            if isinstance(data, dict):
                fn(**data)
            else:
                fn(*data) if isinstance(data, tuple) else fn(data)
            dt = time.perf_counter() - t0
            best = dt if best is None else min(best, dt)
        return best

    # ---------- 函数模式: big_o 拟合复杂度(需 pip install big-o) ----------
    def complexity(self, fn, gen, **kw):
        try:
            import big_o
        except ImportError:
            print("[跳过] 未安装 big-o, 可用: tm.benchmark(fn, gen, sizes=[...]) 替代.")
            return None

        def wrapped(data):
            if isinstance(data, dict):
                return fn(**data)
            return fn(*data) if isinstance(data, tuple) else fn(data)

        best, others = big_o.big_o(wrapped, gen, **kw)
        print("复杂度(big_o 拟合):", best)
        return best

    # ---------- ACM 赛制 IO 模式对拍 ----------
    def io_test(self, solve, cases, strip=True, verbose=True):
        """cases = [(stdin字符串, 期望stdout字符串), ...]
        solve() 从 sys.stdin 读、print 到 sys.stdout. 打补丁后抓取对比."""
        total, passed, fails = len(cases), 0, []
        for stdin_text, expected in cases:
            out, err = io.StringIO(), io.StringIO()
            old_in, old_out, old_err = sys.stdin, sys.stdout, sys.stderr
            sys.stdin, sys.stdout = io.StringIO(stdin_text), out
            sys.stderr = err
            try:
                solve()
            except Exception as e:
                out.write(f"\n[EXCEPTION] {type(e).__name__}: {e}")
            finally:
                sys.stdin, sys.stdout, sys.stderr = old_in, old_out, old_err
            got = out.getvalue()
            ok = (got.strip() == expected.strip()) if strip else (got == expected)
            if ok:
                passed += 1
            else:
                fails.append((stdin_text, expected, got))
        if verbose:
            print(f"IO对拍: 通过 {passed}/{total}")
            for stdin_text, exp, got in fails:
                print(f"  [FAIL] stdin={stdin_text!r}")
                print(f"          期望={exp!r}")
                print(f"          实得={got!r}")
        return passed == total
