# 部署指南

> 本文档包含远程服务器部署的详细操作步骤。实验方案见 [plan-v02.md](./plan-v02.md)。

## 1. 环境要求

- OS: Ubuntu 22.04+ / Rocky Linux 8+
- CPU: ≥32 核 (x86_64)
- RAM: ≥64 GB
- 存储: ≥100 GB 可用
- 软件: g++-11+, cmake 3.20+, Python 3.10+, Docker (可选)

## 2. 快速部署

### 2.1 Docker 方式

```bash
docker build -t tritonsim -f deploy/Dockerfile .
docker run -d --name tritonsim-run \
  -v $(pwd)/output:/output \
  tritonsim
```

### 2.2 裸机方式

```bash
# 安装依赖
sudo apt update && sudo apt install -y \
  build-essential cmake python3-pip \
  libboost-all-dev libyaml-cpp-dev

# 克隆 TritonSim
git clone <repo-url> /opt/TritonSim
cd /opt/TritonSim && mkdir build && cd build
cmake .. && make -j$(nproc)

# 运行实验
python3 ../scripts/run_experiments.py --config baseline.yaml
```

## 3. AWS 部署

```bash
# 启动实例 (按需)
aws ec2 run-instances \
  --image-id ami-0abcdef1234567890 \
  --instance-type c7i.8xlarge \
  --key-name my-key \
  --block-device-mappings DeviceName=/dev/sda1,Ebs={VolumeSize=200}

# 传输文件
rsync -avz --progress ./TritonSim/ ec2-user@<ip>:/home/ec2-user/TritonSim/

# SSH 并运行
ssh ec2-user@<ip>
cd /home/ec2-user/TritonSim/build
cmake -DCMAKE_BUILD_TYPE=Release .. && make -j32
nohup ../scripts/submit_all.sh > experiment.log 2>&1 &
```

## 4. 实验调度

`scripts/run_experiments.py` 自动管理多核并行调度：

```
python3 run_experiments.py \
  --isa rv32i,t20m,t27m \
  --benchmarks crc32,matmult,nbody,st,qsort,fir16,aes128,sha256 \
  --repetitions 30 \
  --parallel 32 \
  --warmup-insts 100000000 \
  --measure-insts 1000000000
```

## 5. 输出与日志

- `output/stats/` — 每个模拟任务的 JSON 统计文件
- `output/aggregated/` — 合并后的 CSV 数据
- `output/logs/` — 运行日志
- `output/plots/` — 自动生成的诊断图
