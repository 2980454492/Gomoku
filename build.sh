#!/bin/bash
#
# Gomoku (五子棋) — 一键构建 & 启动脚本
# 启动方式： ./build.sh
# 项目： Qt5 + CMake + C++11
#

set -euo pipefail

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="${PROJECT_DIR}/build"
PROJECT_NAME="Gomoku"

log_info()  { echo -e "${GREEN}[INFO]${NC}  $*"; }
log_warn()  { echo -e "${YELLOW}[WARN]${NC}  $*"; }
log_error() { echo -e "${RED}[ERROR]${NC} $*"; }
log_step()  { echo -e "${CYAN}[STEP]${NC}  $*"; }

#---------------------------- 检查依赖 ----------------------------#
check_deps() {
    log_step "检查编译环境…"
    local missing=()

    if ! command -v cmake &>/dev/null; then
        missing+=("cmake")
    else
        log_info "cmake    已安装: $(cmake --version | head -1)"
    fi

    if ! command -v g++ &>/dev/null; then
        missing+=("g++")
    else
        log_info "g++      已安装: $(g++ --version | head -1)"
    fi

    # 检查 Qt5 开发库
    if ! dpkg -s qtbase5-dev &>/dev/null; then
        missing+=("qtbase5-dev")
    else
        log_info "qtbase5  已安装"
    fi

    if ! dpkg -s libqt5widgets5t64 &>/dev/null && ! dpkg -s libqt5widgets5 &>/dev/null; then
        missing+=("libqt5widgets5*")
    else
        log_info "Qt5Widgets 已安装"
    fi

    if [[ ${#missing[@]} -gt 0 ]]; then
        log_warn "缺少依赖: ${missing[*]}"
        echo ""
        read -rp "是否自动安装缺失的依赖? (需要 sudo 权限) [Y/n]: " answer
        if [[ "${answer:-y}" =~ ^[Yy]$ ]]; then
            log_step "安装缺失依赖…"
            sudo apt-get update -qq
            sudo apt-get install -y cmake g++ qtbase5-dev libqt5widgets5t64
            log_info "依赖安装完成"
        else
            log_error "请手动安装以下依赖后重试:"
            printf '  sudo apt install %s\n' "${missing[*]}"
            exit 1
        fi
    fi
    echo ""
}

#---------------------------- 构建项目 ----------------------------#
build_project() {
    log_step "创建构建目录…"
    mkdir -p "${BUILD_DIR}"
    cd "${BUILD_DIR}"

    log_step "运行 CMake 配置…"
    cmake "${PROJECT_DIR}" -DCMAKE_BUILD_TYPE=Release

    log_step "编译项目 (使用 $(nproc) 线程)…"
    cmake --build . --config Release --parallel "$(nproc)"

    if [[ -f "${BUILD_DIR}/${PROJECT_NAME}" ]] || [[ -f "${BUILD_DIR}/${PROJECT_NAME}.exe" ]]; then
        log_info "构建成功!"
        echo ""
        # Linux 上给可执行权限
        if [[ -f "${BUILD_DIR}/${PROJECT_NAME}" ]]; then
            chmod +x "${BUILD_DIR}/${PROJECT_NAME}"
        fi
    else
        log_error "构建失败: 未找到生成的可执行文件"
        log_error "请检查上方编译日志"
        exit 1
    fi
}

#---------------------------- 主流程 ----------------------------#
main() {
    echo ""
    echo -e "${CYAN}╔══════════════════════════════════════╗${NC}"
    echo -e "${CYAN}║     🎮  Gomoku (五子棋) 构建工具     ║${NC}"
    echo -e "${CYAN}╚══════════════════════════════════════╝${NC}"
    echo ""

    check_deps
    build_project

    # 询问是否启动
    echo ""
    read -rp "是否立即启动游戏? [Y/n]: " launch
    if [[ "${launch:-y}" =~ ^[Yy]$ ]]; then
        log_info "启动 Gomoku …"
        "${BUILD_DIR}/${PROJECT_NAME}"
    else
        echo ""
        log_info "手动启动命令: ${BUILD_DIR}/${PROJECT_NAME}"
    fi
}

main "$@"
