"""myself/algo 可复用测试机包(由 test_machine.py + test_cases.py 整理而来).

用法:
    from test import TestMachine, machine_704, to_list_node, to_tree
    tm = machine_704()      # 或用 TestMachine() 自己加样例
    tm.test(你的函数)
"""
from .machine import (
    TestMachine,
    equals,
    ListNode,
    TreeNode,
    to_list_node,
    to_tree,
)
from .cases import (
    machine_704,
    machine_35,
    gen_sorted_search,
    ACM_SUM_CASES,
)

__all__ = [
    "TestMachine", "equals", "ListNode", "TreeNode",
    "to_list_node", "to_tree",
    "machine_704", "machine_35", "gen_sorted_search", "ACM_SUM_CASES",
]
