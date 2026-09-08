"""各题可复用的测试用例. 每个 machine_xxx() 返回一个装好用例的 TestMachine.

用法:
    from test import machine_704, machine_35, gen_sorted_search, ACM_SUM_CASES
    tm = machine_704()
    tm.test(你的函数)
"""
from .machine import TestMachine


def machine_704():
    """704 二分查找: 在 [left,right] 左闭右闭找 target, 存在返回下标, 否则返回 -1."""
    tm = TestMachine()
    tm.add(4,  nums=[-1, 0, 3, 5, 9, 12], target=9)   # 示例1
    tm.add(-1, nums=[-1, 0, 3, 5, 9, 12], target=2)   # 示例2(不存在)
    tm.add(0,  nums=[1, 3, 5, 7],      target=1)      # 边界: 首
    tm.add(3,  nums=[1, 3, 5, 7],      target=7)      # 边界: 尾
    tm.add(-1, nums=[],                target=5)      # 边界: 空
    tm.add(0,  nums=[5],               target=5)      # 边界: 单元素
    return tm


def machine_35():
    """35 搜索插入位置: 返回 target 下标, 不存在则返回应插入的位置."""
    tm = TestMachine()
    tm.add(2, nums=[1, 3, 5, 6], target=5)   # 示例1
    tm.add(1, nums=[1, 3, 5, 6], target=2)   # 示例2
    tm.add(4, nums=[1, 3, 5, 6], target=7)   # 示例3
    tm.add(0, nums=[1, 3, 5, 6], target=0)   # 示例4
    return tm


def gen_sorted_search(n, seed=0):
    """benchmark 用: 生成规模 n 的 (升序数组, 目标). 目标取 -1(不存在) 保证最坏走满整棵树."""
    import random
    arr = sorted(random.Random(seed).sample(range(100 * n), n))
    return (arr, -1)


# ACM 赛制: (stdin 字符串, 期望 stdout 字符串)
ACM_SUM_CASES = [
    ("1 2 3\n",   "6\n"),
    ("10 -5 7\n", "12\n"),
    ("\n",        ""),
]
