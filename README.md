# llm_zero_to_hero

大家好呀ヾ(≧▽≦*)o今天你也辛苦了，这里是我的llm相关的学习空间，内容是我自己跟着卡帕西大神和其他llm优秀的课程一步步手搓的notebook笔记，如果有问题和谬误，想法和建议，都可以在issue里面提出来交流哦~

---

## 📋 学习路线总览（24 周）

> 结业目标：从 tokenizer、Transformer、预训练、SFT、偏好优化到 PPO/GRPO 和多模态 VLM，完成完整的从零实现 + 小规模实验链。

---

### Module A：从零实现神经网络与 GPT（Week 1–4）

#### 🤖 Karpathy micrograd — 从标量自动微分到 MLP

从零实现反向传播引擎：`Value` 节点、计算图、链式法则、拓扑排序、梯度累积，逐层组合成 Neuron → Layer → MLP，完成训练循环。

- [x] `Value` 类与基本运算（加减乘除、幂、tanh、exp）
- [x] 计算图构建与 Graphviz 可视化
- [x] 逆拓扑序反向传播（`backward()`）
- [x] `Neuron` → `Layer` → `MLP` 组合
- [x] 平方误差 loss + 梯度下降训练循环
- [x] 梯度清零、共享节点梯度累积的正确语义
- [x] 数值梯度检查与 PyTorch 对照
- [x] 学习率对照实验（lr=0.08 vs lr=5.0 失败分析）
- [ ] 不看 notebook，从空白文件复写最小 `Value` 与 `backward()`
- [ ] 有限差分测试补完

#### 📝 Karpathy makemore — 字符级语言模型

从 bigram 计数出发，逐步引入神经网络、embedding、MLP，最终理解训练诊断与超参数。

- [ ] **Part 1** — Bigram 计数、概率矩阵 P、随机采样、NLL、神经网络 bigram、梯度下降训练
- [ ] **Part 2** — MLP 实现、embedding 查表替代 one-hot、训练诊断
- [ ] **Part 3** — BatchNorm、初始化、梯度统计（按薄弱点选学）
- [ ] **Part 4** — 手动实现 RNN/GRU/LSTM（选学）
- [ ] **Part 5** — attention、Transformer block（选学，与 nanoGPT 重叠则侧重对比）

#### 🏗️ Karpathy Let's build GPT — 从零实现 GPT

从空文件实现一个小 GPT：token/embedding、causal self-attention、multi-head、MLP、residual、layer norm、generation。

- [ ] Causal self-attention 与 multi-head attention
- [ ] Transformer block（attention + MLP + residual + norm）
- [ ] Token embedding + positional embedding
- [ ] Forward / loss / generation 完整链路
- [ ] Shape 测试与 causal mask 测试
- [ ] 5 分钟脱稿讲解 attention 数据流与训练过程

#### 🔤 Tokenizer（BPE）

- [ ] BPE 训练、encode/decode
- [ ] Special tokens、tokenization failure cases
- [ ] 最小 BPE tokenizer

> ⚠️ **闸门 A**：不看资料写出 attention 数据流、训练 loss 与 generation 过程，否则不进入 CS336。

---

### Module B：预训练系统（Week 5–8）

#### 📊 Stanford CS336 — 预训练系统基础

以 CS336 2026 为骨架，建立预训练、数据、系统、评测和后训练的完整地图。

- [ ] Transformer / optimizer / training loop / checkpoint 模块化重构
- [ ] 参数量、FLOPs、显存估算、mixed precision
- [ ] 学习率 schedule、warmup、weight decay、gradient clipping
- [ ] 吞吐与显存分析
- [ ] 文本抽取、质量过滤、去重、污染检测、token 分布
- [ ] 小型预训练数据 pipeline（附过滤前后统计）

#### 🔬 Karpathy build-nanoGPT — 复现 tiny GPT-2

- [ ] 跟 build-nanoGPT 提交历史，从空文件复现
- [ ] 训练/验证曲线、资源账本、数据说明
- [ ] 至少两个 seed 的复现检查

> ⚠️ **闸门 B**：README 能让别人跑通；有训练/验证曲线、资源账本、数据说明和复现检查。

---

### Module C：监督后训练 SFT（Week 9–12）

#### 🎯 Instruction 数据与 SFT

- [ ] Prompt/response、multi-turn、chat template、special tokens
- [ ] Label mask：哪些 token 计算 loss，为什么
- [ ] 数据质量、去重、长度分布、拒答/安全样例
- [ ] Full/partial/LoRA 中至少一种 SFT
- [ ] 手写最小 causal LM SFT loss，再用 TRL `SFTTrainer` 对照

#### 🧪 LoRA 与实验控制

- [ ] LoRA rank / target modules、显存与质量取舍
- [ ] Base vs SFT 对照实验（两种数据或超参数）

#### 📏 后训练评测

- [ ] 自定义评测集、格式遵循、正确性、拒答、风格
- [ ] 至少 30 条测试样例、失败分类、base/SFT 对照

> ⚠️ **闸门 C**：不以 "loss 降了" 结题；至少 30 条测试样例、失败分类和结论边界。

---

### Module D：偏好数据、奖励模型与 DPO（Week 13–16）

#### 🏆 偏好数据与奖励模型

- [ ] Chosen/rejected、成对偏好数据、Bradley–Terry 建模
- [ ] 手写核心损失：`-log sigmoid(r_chosen - r_rejected)`
- [ ] Scalar reward head、pairwise accuracy、margin、校准
- [ ] 训练小 Reward Model，与 TRL `RewardTrainer` 对照
- [ ] 测试长度偏差、位置偏差、格式/奉承偏差

#### 🎨 奖励函数设计

- [ ] 为数学/代码/多模态任务写 3 个 reward function + 单元测试
- [ ] 构造至少 10 条"高奖励但低质量"的攻击样例

#### ⚖️ DPO — 直接偏好优化

- [ ] Reference policy、隐式 reward、beta、chosen/rejected log-prob
- [ ] SFT vs DPO 对照实验（质量、KL/偏移与偏差）

> ⚠️ **闸门 D**：能解释"奖励高不等于真实质量高"，并用测试证明 reward 的至少一个漏洞。

---

### Module E：RL 基础到 PPO / GRPO（Week 17–20）

#### 🎮 RL 基础与 Policy Gradient

- [ ] MDP、state/action/reward/return、on-policy
- [ ] REINFORCE、log-derivative trick、baseline 与方差
- [ ] 小离散环境或极小语言任务上手写 REINFORCE

#### 🔒 PPO — Proximal Policy Optimization

- [ ] Value function、actor-critic、advantage、GAE
- [ ] PPO-Clip、entropy bonus
- [ ] 推导笔记 + 小环境 PPO 实验

#### 🤝 RLHF with PPO

- [ ] Policy / reference / reward / value 四角色
- [ ] Token-level log-prob、sequence reward、KL penalty
- [ ] TRL PPO 实验，记录 reward、KL、长度、质量

#### 🚀 GRPO / RLVR / Reasoning RL

- [ ] Group-relative advantage、verifiable rewards
- [ ] 两个 reward 组合的消融实验

> ⚠️ **闸门 E**：能从 REINFORCE 解释到 PPO/GRPO，不依赖背 Trainer 参数。

---

### Module F：多模态迁移与求职项目（Week 21–24）

#### 👁️ nanoVLM — 最小多模态模型

- [ ] SigLIP/ViT 视觉编码器、modality projector、Llama 风格 decoder
- [ ] 视觉 token、数据流与 loss mask 画图

#### 🧩 MiniGPT-4 经典设计

- [ ] Frozen visual encoder + Q-Former + projection + Vicuna
- [ ] 两阶段训练：大规模粗对齐 + 高质量指令微调
- [ ] nanoVLM vs MiniGPT-4 架构/数据/训练对比

#### 🎓 Capstone — 结业项目

优先方向：**证据感知的多模态模型后训练与评测**

- [ ] 代码与一键复现
- [ ] 数据卡 / 模型卡
- [ ] 训练配置、显存、耗时和曲线
- [ ] Base / SFT / Preference / RL 对照
- [ ] 奖励规格、攻击样例与失败分类
- [ ] 3～5 分钟演示 + 8 分钟面试讲稿

---

## 🧠 核心课程原则

1. **Karpathy** — 建立直觉与从零实现能力
2. **Stanford CS336** — 建立预训练、数据、系统、评测和后训练的完整地图
3. **HuggingFace smol-course + TRL** — 可运行的 SFT、Reward、DPO、PPO/GRPO 实验
4. **OpenAI Spinning Up / Berkeley CS285** — RL 原理，不把 `Trainer` 参数当作理解
5. **nanoVLM + MiniGPT-4** — 训练链迁移到 LLM+CV

---

## ⏰ 每天 2 小时配速

| 模块 | 时间 | 完成定义 |
| --- | ---: | --- |
| 模型研发主线 | 70 分钟 | 代码、推导、实验或评测至少留下一项 |
| 算法 | 30 分钟 | 当天唯一一题；先独立写 |
| 技术英语 | 15 分钟 | 英文原文 + 5 个表达 + 60 秒复述 |
| 收尾 | 5 分钟 | 证据链接、卡点、明天第一步 |

---

## ✅ 每周验收

- 出勤：至少 5 个绿灯/黄灯日
- 理解：能脱稿解释本周核心链路 5 分钟
- 实现：至少一个从空文件开始的可运行产物
- 实验：至少一次 sanity check、对照或失败分析

---

## 🚫 不做什么

- 不先学 LangChain/CrewAI 等应用框架
- 不把完整训练大模型当作前置条件；小模型验证机制
- 不一次跟完多门课；每阶段只有一门主课
- 不跳过评测直接追求"生成结果看起来不错"

