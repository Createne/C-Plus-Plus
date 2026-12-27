# VS Code 连接 Git 与 GitHub 教程

适用于 Windows + VS Code + Git（本机已实测配置完成，可对照检查）。所有命令在 **VS Code 集成终端**（`Ctrl + `` ，默认是 PowerShell）里执行即可，也可以直接用界面操作。

---

## 一、本机已配置好的状态

| 项目 | 当前值 |
| --- | --- |
| VS Code | 1.151.1（自带 Git 集成，无需额外安装 Git 插件） |
| Git | 2.45.1，`C:\Program Files\Git\cmd\git.exe` |
| 用户名 / 邮箱 | `createne` / `3385670387@qq.com` |
| SSH 密钥 | `C:\Users\Lenovo\.ssh\id_ed25519`（私钥）与 `id_ed25519.pub`（公钥） |
| 忽略规则 | 本文件夹 `.gitignore`（忽略 `*.exe`、无后缀编译产物、`.workbuddy/`） |
| 本地提交 | 已完成首次提交，分支 `main` |

换电脑或重装后，从「二、从零配置」重新走一遍即可。

---

## 二、从零配置（只做一次）

### 1. 确认 Git 已安装

```powershell
git --version
```

若提示找不到命令，安装 [Git for Windows](https://git-scm.com/download/win)，一路默认下一步；装完**重启 VS Code**。

### 2. 设置提交身份

```powershell
git config --global user.name "你的GitHub用户名"
git config --global user.email "你的GitHub邮箱"
```

这两项会写进每次提交记录，用户名/邮箱按 GitHub 账号填。

### 3. 生成 SSH 密钥（推荐，免每次输密码）

```powershell
ssh-keygen -t ed25519 -C "你的GitHub邮箱"
```

- `Enter file in which to save the key` → **直接回车**（默认 `C:\Users\Lenovo\.ssh\id_ed25519`）
- `Enter passphrase` → 再按**两次回车**不设密码；若设密码，之后每次推送都要输入

### 4. 把公钥添加到 GitHub

复制公钥到剪贴板：

```powershell
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub" | Set-Clipboard
```

浏览器打开 https://github.com/settings/ssh/new ：

- **Title**：填一个能认出电脑的名字，如 `Lenovo-PC`
- **Key type**：`Authentication key`
- **Key**：`Ctrl + V` 粘贴（是一整行，以 `ssh-ed25519` 开头、以邮箱结尾）

点 **Add SSH key**。

### 5. 测试连通

```powershell
ssh -T git@github.com
```

首次会问 `Are you sure you want to continue connecting (yes/no/[fingerprint])?`，核对指纹是否为 GitHub 官方的
`SHA256:+DiY3wvvV6TuJJhbpZisF/zLDA0zPMSvHdkr4UvCOqU`，确认后输入 `yes` 回车。

出现下面这行就是成功（"不提供 shell 访问"是正常提示）：

```text
Hi 你的用户名! You've successfully authenticated, but GitHub does not provide shell access.
```

> 如果 22 端口连不上（公司网络/防火墙），在 `C:\Users\Lenovo\.ssh\config` 中写入以下内容改走 443 端口：
>
> ```text
> Host github.com
>   HostName ssh.github.com
>   Port 443
>   User git
> ```

### 6. 用 HTTPS + Token 代替 SSH（备选）

不想配密钥也可以：GitHub → 头像 `Settings` → `Developer settings` → `Personal access tokens` → `Tokens (classic)` → 生成时勾选 `repo`。之后仓库地址用 `https://github.com/用户名/仓库名.git`，首次推送时**用户名填 GitHub 用户名、密码粘贴 Token**（不是账号登录密码）。本机 Git 已启用凭据管理器，会记住，不用重复输入。

---

## 三、把当前项目传到 GitHub

### 1. 在 GitHub 新建空仓库

右上角 `+` → **New repository** → 填仓库名（如 `cpp-learning`）→ 选 Public 或 Private → **不要勾选 "Add a README file"、"Add a .gitignore"、License**（避免首次推送冲突）→ **Create repository**。

### 2. 关联并首次推送

复制仓库页面上的 SSH 地址（形如 `git@github.com:createne/cpp-learning.git`），在本文件夹执行：

```powershell
git remote add origin git@github.com:createne/cpp-learning.git
git push -u origin main
```

`-u` 会把 `main` 设为默认上游分支，之后直接 `git push` 即可。刷新 GitHub 页面就能看到全部 53 个文件。

### 3. 克隆已有仓库（换电脑时）

```powershell
git clone git@github.com:createne/cpp-learning.git
```

然后在 VS Code 里 `文件` → `打开文件夹` 选择克隆出来的文件夹。

---

## 四、VS Code 界面操作（日常推荐）

左侧活动栏点 **源代码管理** 图标（或 `Ctrl + Shift + G`）：

| 界面元素 | 作用 |
| --- | --- |
| 左侧文件列表「更改」 | 已修改但未暂存的文件；点文件可直接看红绿差异 |
| 文件旁的 `+` | 暂存（加入下一次提交） |
| 上方消息输入框 | 填写本次提交说明，如 `新增 STL 示例` |
| **提交已暂存的更改**（✔ 按钮，`Ctrl + Enter`） | 保存到本地仓库 |
| **同步更改** | 先拉取远端、再推送本地，一步完成 |
| 底部状态栏分支名 | 点击可新建/切换分支 |
| 提交 / 提交历史 | 查看每次提交记录与改动 |

**最适合新手的节奏**：改代码 → 测试能跑 → `Ctrl+Shift+G` → 全选暂存 → 写一句说明 → 点「提交已暂存的更改」→ 点「同步更改」上传。

---

## 五、常用命令速查

| 目的 | 命令 |
| --- | --- |
| 查看状态 | `git status` |
| 暂存全部改动 | `git add .` |
| 提交 | `git commit -m "说明"` |
| 上传 | `git push` |
| 拉取 | `git pull` |
| 查看提交历史 | `git log --oneline` |
| 看未暂存的改动 | `git diff` |
| 撤销工作区某文件修改 | `git restore 文件名` |
| 新建并切换分支 | `git checkout -b 分支名` |
| 切回 main | `git checkout main` |
| 合并分支 | `git merge 分支名` |
| 查看远程仓库地址 | `git remote -v` |

---

## 六、常见报错与处理

| 现象 | 原因与解决 |
| --- | --- |
| `Git: fatal: You have nothing to amend.` | 点到了「修正上一次提交（Amend）」但还没有任何提交。点「取消」，改点「提交已暂存的更改」 |
| `Permission denied (publickey)` | 公钥没加成功或没保存到 GitHub。检查 `github.com/settings/ssh/new` 里的公钥是否完整，再跑 `ssh -T git@github.com` |
| `Host key verification failed` | 首次连接未确认主机指纹。手动跑一次 `ssh -T git@github.com` 并输入 `yes` |
| `! [rejected] main -> main (fetch first)` | GitHub 上有本地没有的提交（如建仓库时勾了 README）。先 `git pull --rebase origin main` 再 `git push` |
| `fatal: remote origin already exists` | 已经关联过远程。用 `git remote set-url origin 地址` 修改，不要重复 add |
| `Git 每次都让我输密码` | 用的是 HTTPS 方式。改用 SSH，或确认 `git config credential.helper` 为 `manager` |
| 编译产物总出现在待提交列表 | 补进 `.gitignore`，再执行 `git rm --cached 文件名` 从暂存区移除（磁盘文件不删） |
| 中文文件名显示为 `\345\237\272...` | 只是 Git 默认转义显示，不影响内容。用 `git -c core.quotepath=false status` 可看中文 |
| 提示 `LF will be replaced by CRLF` | Windows 换行符自动转换提示，不影响提交，可忽略 |

---

## 七、本项目的两个注意事项

1. **不要提交可执行文件**：`Ctrl + Shift + B` 会在源码旁生成 `.exe`；用 Code Runner 还会生成无后缀的同名二进制（其默认命令 `g++ ... -o $fileNameWithoutExt` 不带 `.exe`）。这两类都已写进 `.gitignore`，不会误传。
2. **提交粒度保持小而清晰**：本仓库按 `1.基础语法` ～ `9.文件与异常` 分类，每份 `.cpp` 独立可运行。新增示例时建议一次只提交一个知识点，提交说明写清楚改了什么，以后回滚和复习都方便。
