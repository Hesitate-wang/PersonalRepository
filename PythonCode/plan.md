# AI Infra + 模型后训练与推理优化 详细学习计划（量化版）

> **总周期**：8~12个月（按每天有效学习6~8小时计算）  
> **输出形式**：本计划包含具体时间建议、可量化目标和配套代码练习。每完成一项可勾选 ✅

---

## 📅 总体时间规划表

| 阶段 | 主题 | 建议周数 | 关键产出 |
|------|------|----------|----------|
| 一 | 基础构建 | 12周（3个月） | 能独立实现Transformer、打包推理镜像 |
| 二 | 后训练技术实战 | 12周（3个月） | 完成LoRA微调、RLHF/DPO实验 |
| 三 | 推理优化与部署 | 12周（3个月） | 部署vLLM/SGLang/TensorRT-LLM并压测 |
| 四 | 综合实战与求职 | 8~12周（2~3个月） | 完成企业级推理系统 + 面试准备 |

---

## 阶段一：基础构建（12周）

### 模块 1.1 Python + 深度学习基础（4周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| Python高级特性（生成器、装饰器、上下文管理器、多线程/进程） | 1周 | 独立写出5个常用装饰器；掌握`concurrent.futures` | **练习**：实现一个可配置的模型推理流水线，支持串行和并行执行，并比较耗时 |
| PyTorch核心（Tensor操作、autograd、Dataset/Dataloader、nn.Module） | 2周 | 自定义DataLoader处理1GB以上数据；手动实现反向传播 | **练习**：用PyTorch从零实现一个两层神经网络的训练循环，保存/加载checkpoint |
| NumPy基础（广播、向量化、einsum） | 0.5周 | 能用einsum实现注意力矩阵乘法 | **练习**：用NumPy实现多头注意力的前向计算（无框架依赖） |
| 数据结构与算法（针对Infra方向） | 0.5周 | 掌握LRU、优先队列、内存池基本实现 | **练习**：实现一个固定大小的KV缓存，支持LRU淘汰策略，用于模拟推理缓存 |

### 模块 1.2 C++ + 系统基础（4周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| C++基础（指针、引用、动态内存、智能指针） | 1.5周 | 能独立编写无内存泄漏的类；理解RAII | **练习**：实现一个Tensor封装类，管理连续内存，支持引用计数或unique_ptr |
| 现代C++（auto、lambda、移动语义、STL容器） | 1.5周 | 熟练使用vector、unordered_map、string_view | **练习**：实现一个简单的Tokenizer（基于BPE基本逻辑），对文本进行编解码 |
| Linux系统编程（文件IO、内存映射、socket编程基础） | 1周 | 编写一个多线程socket server处理简单请求 | **练习**：实现一个echo server，并压测（使用wrk或自定义client） |

### 模块 1.3 Docker + Kubernetes 基础（2周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| Dockerfile编写、镜像分层、docker-compose | 1周 | 能将任意PyTorch模型打包成生产级镜像（<2GB） | **练习**：编写Dockerfile部署一个FastAPI + PyTorch推理服务，支持`/predict`端点 |
| Kubernetes核心概念（Pod、Service、Deployment、ConfigMap） | 1周 | 能在本地minikube上部署无状态推理服务 | **练习**：编写Deployment yaml，配置资源限制（CPU/GPU），水平伸缩至2个副本 |

### 模块 1.4 Transformer 核心实现（2周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| 从零实现Self-Attention、MultiHeadAttention | 1周 | 实现与PyTorch官方结果一致的MHA | **练习**：实现带有causal mask的Attention；验证时间复杂度O(n²) |
| 完整Transformer Block（FFN、LayerNorm、残差） | 0.5周 | 搭建一个小型GPT（如6层，256维） | **练习**：训练该GPT在莎士比亚文本上，观察loss下降 |
| 模型结构与权重格式转换（safetensors / bin / pt） | 0.5周 | 能写脚本互转格式，并验证推理一致性 | **练习**：加载HuggingFace上的一个mini模型（如distilbert），导出为safetensors，再重新加载推理 |

**阶段一结束检验**：  
✅ 能用自己的代码跑通一个完整的Transformer训练+推理（哪怕很小）  
✅ 能用Docker+K8s部署一个PyTorch模型并收到http响应  

---

## 阶段二：后训练技术实战（12周）

### 模块 2.1 监督微调（SFT）与 LoRA（4周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| 构建指令微调数据集（Alpaca格式、ShareGPT） | 1周 | 处理至少10k条对话数据，构建train/valid split | **练习**：写脚本将原始json转换为适用于`transformers`的chat template，并用tokenizer统计长度分布 |
| 全参数微调一个7B模型（用DeepSpeed ZeRO-2/3） | 1.5周 | 在单机8卡或2台机器上跑通LLaMA 7B微调 | **练习**：使用DeepSpeed配置ZeRO-3，记录训练throughput（tokens/s）和显存占用 |
| LoRA微调（peft库） | 1.5周 | 掌握target_modules选择、rank与alpha关系 | **练习**：对Qwen2-7B使用LoRA微调数学推理任务（如GSM8K子集），比较与全参数调优的显存/效果差异 |

### 模块 2.2 量化微调 QLoRA（2周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| 4-bit NormalFloat量化原理 | 0.5周 | 理解双重量化和分页优化器 | **练习**：用bitsandbytes加载4bit模型，并对比FP16的内存占用 |
| QLoRA完整训练流程 | 1.5周 | 在单张24GB GPU上微调7B模型 | **练习**：使用Unsloth或bitsandbytes训练一个QLoRA模型，保存适配器并合并测试 |

### 模块 2.3 对齐技术：RLHF / DPO（4周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| RLHF原理（奖励模型、PPO） | 1周 | 能画出完整的四步流程图 | **练习**：基于TRL库训练一个奖励模型（用人工偏好数据），并写一个脚本计算准确率 |
| DPO（Direct Preference Optimization） | 1.5周 | 理解DPO loss与Bradley-Terry模型关系 | **练习**：使用DPO训练一个对话模型，对比SFT模型在无害性上的提升 |
| 偏好数据构建与评估 | 1.5周 | 构建一个包含500条对比对的数据集 | **练习**：用LLM-as-Judge自动生成偏好对，并训练DPO，测量胜率（GPT-4或人工） |

### 模块 2.4 后训练评估与持续学习（2周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| 评估基准（MMLU、GSM8K、HumanEval） | 1周 | 能跑通lm-evaluation-harness | **练习**：对微调前后模型进行评测，生成对比雷达图 |
| 持续学习（EWC、经验回放） | 1周 | 实现一个简单增量学习实验 | **练习**：在连续两个任务上训练模型，使用EWC防止遗忘，绘制准确率曲线 |

**阶段二结束检验**：  
✅ 至少完成两个模型的微调（一个LoRA，一个DPO/RLHF）  
✅ 能复现出比原模型在特定任务上提升5%以上的指标  

---

## 阶段三：推理优化与部署（12周）

### 模块 3.1 vLLM 深度学习与压测（3周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| PagedAttention原理 | 0.5周 | 画出KV cache分页示意图 | **练习**：修改vLLM源码中的`block_size`，观察吞吐变化（记录实验数据） |
| vLLM离线推理与在线服务 | 1周 | 能加载任意HuggingFace模型并启动openai兼容接口 | **练习**：使用vLLM部署Llama 3 8B，用`wrk`或`locust`进行并发压测，绘制延迟-吞吐曲线 |
| 量化集成（AWQ、GPTQ、FP8） | 0.5周 | 对比W4A16与FP16的性能差异 | **练习**：在vLLM中加载GPTQ模型，测量首token延迟（TTFT）和每token延迟（TPOT） |
| 调度策略（FCFS、continuous batching） | 1周 | 理解迭代级调度对吞吐的影响 | **练习**：编写模拟脚本，对比固定批处理与连续批处理的平均排队延迟 |

### 模块 3.2 SGLang 低延迟优化（2周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| RadixAttention原理 | 0.5周 | 理解前缀共享复用机制 | **练习**：构造一组共享前缀的prompt（如多轮对话），测量SGLang对比vLLM的首token延迟改善 |
| 并行解码（parallel decoding） | 0.5周 | 能启用多token预测 | **练习**：在SGLang中开启`--tp 2`和`--parallel-generation`，对比原生的速度提升 |
| 自定义runtime后端 | 1周 | 编写一个简单的自定义attention kernel集成 | **练习**：用Triton写一个fused attention kernel，并在SGLang中替换默认实现，验证正确性 |

### 模块 3.3 TensorRT-LLM 极致优化（3周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| TensorRT-LLM 模型转换（从HuggingFace） | 1周 | 成功将7B模型转成TRT engine | **练习**：使用`trtllm-build`构建LLaMA模型，对比FP16和INT8的吞吐量 |
| In-flight batching 与 paged kv cache | 1周 | 理解vLLM类似但更底层的实现 | **练习**：修改builder配置，尝试不同的max_batch_size，分析对显存和延迟的影响 |
| 自定义Plugin | 1周 | 写一个简单的GELU plugin | **练习**：实现一个融合的MLP plugin，并在TRT-LLM中替换原有MLP，验证性能提升 |

### 模块 3.4 分布式推理与监控（4周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| 张量并行（TP）与流水线并行（PP） | 1周 | 能在4卡上运行TP=4模型推理 | **练习**：用vLLM或SGLang启动TP=4，用`nvidia-smi`观察每张卡的通信流量 |
| NCCL通信原语（allreduce、allgather） | 1周 | 手写一个微型allreduce | **练习**：用Python + cupy或PyTorch实现ring-allreduce，并与NCCL对比正确性 |
| 推理服务监控（Prometheus + Grafana） | 1周 | 导出vLLM指标并展示 | **练习**：部署vLLM开启`--metrics`，配置Prometheus抓取，Grafana展示QPS、延迟百分位 |
| 自动扩缩容（HPA based on queue length） | 1周 | 基于自定义指标实现K8s HPA | **练习**：部署vLLM + KEDA，根据pending请求数量自动增加replicas |

**阶段三结束检验**：  
✅ 三种推理框架都能部署并完成性能对比实验（输出一份对比报告）  
✅ 完成一次从原始模型到量化、分布式部署、监控的全流程  

---

## 阶段四：综合实战与求职（8~12周）

### 模块 4.1 企业级推理系统综合项目（5周）

**项目目标**：构建一个支持后训练（DPO）优化、支持Fast/Slow双模式、可大规模部署的推理系统。

| 子任务 | 时间 | 量化目标 | 代码交付物 |
|--------|------|----------|------------|
| 后训练模型准备 | 1周 | 使用DPO微调一个7B对话模型 | 模型适配器权重、评估报告（胜率） |
| 推理框架选型与优化 | 1.5周 | 对比vLLM和TensorRT-LLM，选择更优者 | 性能对比表格（延迟/吞吐/成本） |
| 双模式设计 | 1周 | Fast模式使用INT4 + 推测解码；Slow模式使用FP16 + CoT | 两套engine配置，API支持`mode`参数 |
| K8s部署 + 监控 | 1.5周 | 实现自动伸缩、金丝雀发布、滚动更新 | Helm chart、Grafana大盘、SLA告警规则 |

### 模块 4.2 性能分析与瓶颈定位专项（2周）

| 学习内容 | 时间 | 量化目标 | 代码练习 |
|----------|------|----------|----------|
| Nsight Systems / Nsight Compute 使用 | 1周 | 能定位kernel launch overhead、显存带宽瓶颈 | **练习**：对vLLM或自定义kernel进行profiling，找出最耗时的3个kernel并分析原因 |
| 火焰图生成与解读 | 1周 | 生成Python/C++混合栈的火焰图 | **练习**：使用py-spy或perf录制推理服务，生成火焰图，优化一个热点函数 |

### 模块 4.3 面试题库与项目复盘（3~5周）

| 内容 | 时间 | 量化目标 |
|------|------|----------|
| 整理个人技术博客/文档 | 1周 | 至少输出3篇深度文章（如“从零实现连续批处理”、“QLoRA实战坑点”） |
| 准备算法与系统设计题 | 1.5周 | 刷LeetCode 50道中等+30道hard（侧重数组、树、动态规划）；系统设计设计一个推理平台 |
| 模拟面试（Infra方向） | 1.5周 | 完成至少5次模拟面试，录制复盘 |

**阶段四最终检验**：  
✅ 完整项目代码仓库 + 部署文档 + 压测报告  
✅ 拿到至少两家公司的技术面试通过（或明确拿到offer意向）

---

## 📚 补充资源与工具

- **论文阅读清单**（每周1~2篇，深度理解）：
  - Attention Is All You Need
  - LoRA
  - PagedAttention (vLLM)
  - DPO
  - FlashAttention 1/2/3
- **书籍**：
  - 《Designing Data-Intensive Applications》（第10-12章分布式系统）
  - 《CUDA Programming: A Developer's Guide》
- **硬件建议**：至少一块24GB显存GPU（如RTX 3090/4090或A10），或使用云GPU（按需）

---

## ✅ 进度追踪表（可复制到本地标记）

| 模块 | 计划完成日期 | 实际完成日期 | 代码练习完成度（%） | 自评笔记 |
|------|--------------|--------------|----------------------|-----------|
| 1.1 Python+DL | | | | |
| 1.2 C++系统 | | | | |
| ... | | | | |

---

> 💡 **使用说明**：将以上Markdown复制到本地（如Obsidian、Typora、Notion），每完成一项练习即可勾选或填写进度。建议每周末做一次复盘，调整下周计划。

祝你学习高效，早日成为顶尖的AI Infra工程师！