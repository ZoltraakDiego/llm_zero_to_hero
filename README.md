# llm_zero_to_hero

大家好呀ヾ(≧▽≦*)o今天你也辛苦了，这里是我的llm相关的学习空间，内容是我自己跟着卡帕西大神和其他llm优秀的课程一步步手搓的notebook笔记，如果有问题和谬误，想法和建议，都可以在issue里面提出来交流哦~

---

## 📋 学习路线总览（24 周）

> 从 tokenizer、Transformer、预训练、SFT、偏好优化到 PPO/GRPO 和多模态 VLM，每门课以手写核心代码 + 小规模实验推进。

---

### Module A：从零实现神经网络与 GPT（Week 1–4）

> 📺 [Karpathy Zero to Hero 播放列表](https://www.youtube.com/playlist?list=PLAqhIrjkxbuWI23v9cThsA9GvCAUhRvKZ) · [micrograd](https://github.com/karpathy/micrograd) · [makemore](https://github.com/karpathy/makemore) · [nanoGPT](https://github.com/karpathy/nanoGPT) · [Let's build GPT](https://www.youtube.com/watch?v=kCc8FmEb1nY) · [Tokenizer](https://www.youtube.com/watch?v=zduSFxRajkE)

#### 🤖 Karpathy micrograd — 从标量自动微分到 MLP · [📓 notebook](micrograd/main.ipynb)

从零实现反向传播引擎，逐层组合成 Neuron → Layer → MLP，完成训练。

- [x] 有限差分定义验证导数
- [x] `Value` 节点：`data`、`grad`、`_prev`、`_op`、`_backward` 闭包
- [x] 运算重载：`+`、`*`、`/`、`**`、`tanh`、`exp`、`__neg__`、`__sub__`
- [x] 逆拓扑序 `backward()`：DFS 后序遍历 + 链式法则
- [x] Graphviz `draw_dot` 可视化计算图
- [x] 梯度累加 `+=` vs 覆盖 `=` 的语义差异（共享节点/分支图）
- [x] PyTorch `autograd` 对照验证
- [x] `Neuron` → `Layer` → `MLP` 组合与 `parameters()` 收集
- [x] 平方误差 loss + 梯度下降训练循环（清零 → 前向 → loss → 反向 → 更新）
- [x] 学习率对照实验：`lr=0.08` 正常收敛 vs `lr=5.0` 失败分析
- [x] 二分类实验：`2→4→4→1` 全批量训练，MSE loss，tanh 激活
- [x] MLP 前向 shape 追踪：`3→4→4→1` 参数量核算（41 个参数）
- [x] Gradient accumulation：图内累加（链式法则）vs 跨 batch 累加（防梯度残留）vs 有意的微批次累积

#### 📝 Karpathy makemore — 字符级语言模型 · [📓 notebook](makemore/main.ipynb) · [📓 MLP](makemore/main_mlp.ipynb) · [📄 论文](<makemore/a neural probabilistic language model.pdf>)

从 bigram 计数出发，逐步引入神经网络、embedding、MLP（参考 Bengio《A Neural Probabilistic Language Model》）。

- [x] 数据集：`names.txt`（32,033 个名字），`<S>`/`<E>` 包装
- [x] Bigram 计数：`collections.Counter` 统计字符对出现次数
- [x] 共现矩阵 `N`（28×28 → 27×27）：字母 a–z + `.` 特殊符
- [x] `stoi` / `itos` 字符↔索引映射，`.` 索引为 0 同时表示开始/结束
- [x] 概率矩阵 `P`：行归一化（`P.sum(1, keepdim=True)` + 广播机制）
- [x] `torch.multinomial` 按概率采样生成新名字
- [x] 均匀分布对照：验证 bigram 模型确实比随机好
- [x] 负对数似然损失（NLL）：`-Σ log P(ch_i | ch_{i-1})`
- [x] 模型平滑（Laplace smoothing / add-1）：消除零概率 → inf 问题
- [x] 数据集构造：`xs`（前一个字符索引）→ `ys`（下一个字符索引），228,146 条
- [x] One-hot 编码：`F.one_hot(xs, num_classes=27).float()`
- [x] 单层线性模型：`y_hat = xs @ W + b`，理解 one-hot × 权重 = 查表
- [x] Softmax + logit 概念：一层线性在交叉熵下收敛到 log-count
- [x] MLP 实现：`nn.Module` 子类（`main.ipynb`，踩坑记录见 Bug 1–5）
- [x] Embedding 查表替代 one-hot：`C = randn(27,2)`，`C[X]` 直接索引 ≡ `one_hot @ C`
- [x] MLP 隐藏层前向：`emb` 展平（`cat`/`unbind`/`view(-1,6)`）→ `@ W1 + B`
- [x] 张量基础：`torch.randn` 位置参数、`storage` 连续存储与 `view` 原地 reshape
- [ ] MLP 输出层 + softmax + 交叉熵训练循环（进行中）
- [ ] 训练/验证/测试集划分与过拟合诊断
- [ ] BatchNorm、初始化、梯度统计（按薄弱点选学）
- [ ] RNN / GRU / LSTM 手动实现（选学）

#### 🏗️ Karpathy Let's build GPT — 从零实现 GPT

从空文件实现一个小 GPT：token embedding、causal self-attention、multi-head、MLP、residual、layer norm、generation。

- [ ] Token embedding + positional embedding
- [ ] Causal self-attention（masked attention、scaled dot-product）
- [ ] Multi-head attention：多注意力头并行 + 拼接投影
- [ ] Transformer block：attention + MLP + residual connection + layer norm
- [ ] Forward / loss / generation 完整链路
- [ ] Causal mask shape 验证与 attention 权重可视化

#### 🔤 Tokenizer — BPE 分词

- [ ] BPE 训练：初始词汇表 → pair 统计 → merge → 迭代
- [ ] `encode` / `decode`：文本 ↔ token id 序列
- [ ] Special tokens：`<|endoftext|>`、`<|im_start|>` 等
- [ ] Tokenization failure cases：大小写、数字、unicode、多语言

---

### Module B：预训练系统（Week 5–8）

> 📖 [Stanford CS336 (Spring 2026)](https://web.stanford.edu/class/cs336/) · [nanoGPT](https://github.com/karpathy/nanoGPT)

#### 📊 预训练系统基础

- [ ] Transformer / optimizer / training loop / checkpoint 模块化重构
- [ ] 参数量、FLOPs 与显存估算（activation / optimizer states / mixed precision）
- [ ] 学习率 schedule：warmup + cosine decay、weight decay、gradient clipping
- [ ] 数据 pipeline：文本抽取、质量过滤、去重、污染检测、token 分布统计
- [ ] 吞吐分析：`tokens/sec`、`MFU`、`batch size`、`sequence length`

#### 🔬 Karpathy build-nanoGPT — 复现 tiny GPT-2

- [ ] 从空文件跟 build-nanoGPT 提交历史复现
- [ ] 训练/验证 loss 曲线、资源账本、数据说明
- [ ] 多 seed 复现一致性检查

---

### Module C：监督后训练 SFT（Week 9–12）

> 📖 [HuggingFace smol-course](https://github.com/huggingface/smol-course) · [TRL](https://github.com/huggingface/trl)

#### 🎯 Instruction 数据与 SFT

- [ ] Prompt/response、multi-turn、chat template（system/user/assistant）
- [ ] Label mask：只在 assistant response 上计算 loss
- [ ] 数据质量：去重、长度分布、拒答/安全样例、污染检测
- [ ] Full fine-tuning / partial / LoRA 对比
- [ ] 手写 causal LM SFT loss（shifted cross-entropy），与 TRL `SFTTrainer` 对照

#### 🧪 LoRA 与实验控制

- [ ] LoRA 原理：低秩分解 `W + BA`、rank 与 target modules 选择
- [ ] 显存与质量取舍、训练稳定性
- [ ] Base vs SFT 对照实验

#### 📏 后训练评测

- [ ] 自定义评测集：格式遵循、正确性、拒答、风格
- [ ] 自动指标 vs LLM judge vs 人工评测的适用边界

---

### Module D：偏好数据、奖励模型与 DPO（Week 13–16）

> 📖 [HuggingFace smol-course](https://github.com/huggingface/smol-course) · [TRL](https://github.com/huggingface/trl)

#### 🏆 偏好数据与奖励模型

- [ ] Chosen/rejected 成对偏好数据、Bradley–Terry pairwise logistic 建模
- [ ] 手写奖励模型损失：`-log σ(r_chosen - r_rejected)`
- [ ] Scalar reward head、pairwise accuracy、margin、校准与 OOD
- [ ] 偏差检测：长度偏差、位置偏差、格式/奉承偏差

#### 🎨 奖励函数设计

- [ ] Outcome reward / process reward / rule-based verifier / model judge 区分
- [ ] Reward hacking / Goodhart's law：高奖励≠高质量
- [ ] 奖励函数单元测试 + 攻击样例构造

#### ⚖️ DPO — 直接偏好优化

- [ ] Reference policy、隐式 reward `β·log(π_θ/π_ref)`、chosen/rejected log-prob
- [ ] DPO 与 RLHF/PPO 的区别：无显式 reward model、无在线采样
- [ ] SFT vs DPO 对照实验

---

### Module E：RL 基础到 PPO / GRPO（Week 17–20）

> 📖 [OpenAI Spinning Up](https://spinningup.openai.com/) · [Berkeley CS285](https://rail.eecs.berkeley.edu/deeprlcourse/) · [TRL](https://github.com/huggingface/trl)

#### 🎮 RL 基础与 Policy Gradient

- [ ] MDP：state、action、reward、return、discount factor
- [ ] On-policy vs off-policy、credit assignment
- [ ] REINFORCE：log-derivative trick、baseline 减方差
- [ ] 离散环境手写 REINFORCE

#### 🔒 PPO — Proximal Policy Optimization

- [ ] Value function、actor-critic、advantage、GAE
- [ ] PPO-Clip 目标：`min(r·A, clip(r, 1-ε, 1+ε)·A)`
- [ ] Entropy bonus 与探索

#### 🤝 RLHF with PPO

- [ ] Policy / reference model / reward model / value model 四角色
- [ ] Token-level log-prob、sequence-level reward broadcast、KL penalty
- [ ] Reward whitening / normalization、rollout 与 minibatch

#### 🚀 GRPO / RLVR

- [ ] Group-relative advantage：组内标准化替代 value model
- [ ] Verifiable rewards：格式 reward + 正确性 reward 组合
- [ ] 多 reward 消融实验与 reward hacking 监控

---

### Module F：多模态迁移（Week 21–24）

> 📖 [nanoVLM](https://github.com/nanoVLM/nanoVLM) · [MiniGPT-4](https://github.com/Vision-CAIR/MiniGPT-4)

#### 👁️ nanoVLM — 最小多模态模型

- [ ] SigLIP/ViT 视觉编码器 + modality projector
- [ ] Llama 风格 decoder、视觉 token 注入
- [ ] 多模态数据流与 loss mask 设计

#### 🧩 MiniGPT-4 经典设计

- [ ] Frozen visual encoder + Q-Former + linear projection + frozen LLM
- [ ] 两阶段训练：大规模粗对齐 + 高质量指令微调
- [ ] nanoVLM vs MiniGPT-4 架构/数据/训练对比

#### 🎓 Capstone — 结业项目

> 优先方向：证据感知的多模态模型后训练与评测

- [ ] 一键复现代码
- [ ] 数据卡 / 模型卡
- [ ] 训练配置、显存、耗时和曲线
- [ ] Base / SFT / Preference / RL 对照实验

---

## 🚫 不做什么

- 不先学 LangChain/CrewAI 等应用框架
- 不把完整训练大模型当作前置条件；小模型验证机制
- 不一次跟完多门课；每阶段只有一门主课
- 不跳过评测直接追求"生成结果看起来不错"
