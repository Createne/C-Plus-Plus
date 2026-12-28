# VS Code 与 GitHub 项目管理教程

适用于 Windows + VS Code + Git。命令在 VS Code 集成终端（按 Ctrl + 反引号键打开，默认 PowerShell）执行，也可以全部用界面操作。

---

## 一、本机现状

| 项目 | 当前值 |
| --- | --- |
| VS Code / Git | 1.151.1（自带 Git 集成，不用装插件）/ 2.45.1 |
| 提交身份 | `createne` / `3385670387@qq.com` |
| SSH 密钥 | `C:\Users\Lenovo\.ssh\id_ed25519`（私钥）与 `.pub`（公钥） |
| 线上仓库 | https://github.com/Createne/C-Plus-Plus |
| 忽略规则 | 本文件夹 `.gitignore`：`*.exe`、历史无后缀编译产物、`.workbuddy/` |

换电脑后按「二」重配一次即可。

---

## 二、首次连接 GitHub（只做一次）

```powershell
# 1. 确认 Git 已装（没有就装 Git for Windows 后重启 VS Code）
git --version

# 2. 设置提交身份
git config --global user.name "你的GitHub用户名"
git config --global user.email "你的GitHub邮箱"

# 3. 生成 SSH 密钥：路径和密钥密码都直接回车
ssh-keygen -t ed25519 -C "你的GitHub邮箱"

# 4. 复制公钥
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub" | Set-Clipboard
```

打开 https://github.com/settings/ssh/new ：Title 填 `Lenovo-PC`，Key type 选 `Authentication key`，`Ctrl + V` 粘贴公钥（完整一行，以 `ssh-ed25519` 开头），点 **Add SSH key**。

验证：

```powershell
ssh -T git@github.com
```

首次询问主机指纹时，核对为 GitHub 官方的 `SHA256:+DiY3wvvV6TuJJhbpZisF/zLDA0zPMSvHdkr4UvCOqU` 后输入 `yes`。看到 `Hi Createne! You've successfully authenticated, but GitHub does not provide shell access.` 即成功（末尾那句是正常提示，不是报错）。

> 22 端口被拦：在 `C:\Users\Lenovo\.ssh\config` 写 `Host github.com` / `HostName ssh.github.com` / `Port 443` / `User git`。
> 不想配 SSH：改用 HTTPS 地址 + Personal Access Token（GitHub → Settings → Developer settings → Tokens，勾选 `repo`），首次推送时密码处粘贴 Token，凭据管理器会记住。

---

## 三、一个文件夹一个项目

### 核心规则

- **一一对应靠 `.git\config`**：每个项目文件夹内隐藏的 `.git\config` 里有一条 `[remote "origin"] url = git@github.com:Createne/仓库名.git`，一个文件夹只绑一个仓库，不用另记映射表
- **切换打开的文件夹后**，提交/同步只作用于这个文件夹的仓库，不会传到上一个项目
- 建议**一个项目一个 VS Code 窗口**（`Ctrl + Shift + N` 新建窗口再打开文件夹），不要把多个项目都加进同一个工作区

### 确认当前对应关系

```powershell
git rev-parse --show-toplevel   # 当前仓库对应哪个文件夹
git remote -v                   # 它连着哪个 GitHub 仓库
```

一次性列出父目录下所有项目的绑定（把路径换成你的项目父目录）：

```powershell
Get-ChildItem "C:\Users\Lenovo\Desktop\vs" -Directory | ForEach-Object {
    if (Test-Path (Join-Path $_.FullName ".git")) {
        $url = git -C $_.FullName remote get-url origin 2>$null
        "{0,-24} -> {1}" -f $_.Name, $url
    } else { "{0,-24} -> (未初始化 Git)" -f $_.Name }
}
```

再对照 https://github.com/Createne?tab=repositories 的仓库列表即可。本机当前结果：`C++ -> Createne/C-Plus-Plus`，`linux -> (未初始化 Git)`。

两个注意点：在子目录里执行 git 命令会自动**向上找** `.git`，仍操作同一个仓库；从旧项目**复制**来的文件夹若带着旧 `.git`，会继续传到旧仓库，务必先跑 `git remote -v` 核对。

### 新项目上传到 GitHub（线上还没建）

1. VS Code 打开项目文件夹，先跑 `git rev-parse --show-toplevel`：若报 `not a git repository` 说明干净；若输出的是别的文件夹，说明项目嵌在父仓库里，需先挪出去。有编译产物先建 `.gitignore`
2. 本地初始化并提交：

```powershell
git init
git branch -M main
git add .
git commit -m "init: 项目初始化"
```

3. GitHub 右上角 `+` → **New repository** → 填名字（建议与文件夹同名）→ 选 Public / Private → **不要勾选 Add a README file / .gitignore / License**（保证空仓库，避免首次推送被拒）→ **Create repository**
4. 复制仓库页绿色 `<> Code` 的 SSH 地址，关联并推送：

```powershell
git remote add origin git@github.com:Createne/项目名.git
git push -u origin main
```

**已有 `.git` 只需改绑**：指错仓库用 `git remote set-url origin 地址`，缺 origin 用 `git remote add origin 地址`。
**更省事的替代路线**：先建空仓库 → `git clone 地址` → 把代码复制进克隆出的文件夹 → `git add .` → `git commit` → `git push`（`.git`、分支、远程地址全自动配好）。

---

## 四、多个 GitHub 账号（个人 + 公司）

同一个账号下的任意多个项目共用一把密钥，**不用切换**。只有不同账号才需要给 `github.com` 配别名：

```powershell
ssh-keygen -t ed25519 -f "$env:USERPROFILE\.ssh\id_ed25519_personal" -C "个人邮箱"
ssh-keygen -t ed25519 -f "$env:USERPROFILE\.ssh\id_ed25519_work" -C "公司邮箱"
```

把两个 `.pub` 分别加到各自的 GitHub 账号，再编辑 `C:\Users\Lenovo\.ssh\config`（无扩展名）：

```text
Host github-personal
  HostName github.com
  User git
  IdentityFile ~/.ssh/id_ed25519_personal
  IdentitiesOnly yes

Host github-work
  HostName github.com
  User git
  IdentityFile ~/.ssh/id_ed25519_work
  IdentitiesOnly yes
```

`Host` 是本地别名，`User git` 固定不改。验证用 `ssh -T git@github-personal` / `ssh -T git@github-work`；克隆或改绑时用别名代替 `github.com`：

```powershell
git clone git@github-work:公司用户名/项目.git
git remote set-url origin git@github-work:公司用户名/项目.git
```

URL 里「用户名」仍写仓库所属账号。不同仓库再单独设置提交身份（**不加 `--global`**，只作用于当前仓库）：

```powershell
git config user.name "公司用户名"
git config user.email "公司邮箱"
```

> 若同时用了 443 端口绕行，需把 `Port 443` 写进每个 `Host` 块（或合并为 `Host github.com github-personal github-work` 共用一段），别名不会继承。

---

## 五、VS Code 日常管理

按 `Ctrl + Shift + G`（左侧「源代码管理」）：

| 界面元素 | 作用 |
| --- | --- |
| 「更改」列表 | 改动的文件，点开看红绿差异（红=删、绿=增） |
| 文件旁 `+` | 暂存（决定本次提交包含哪些文件） |
| 消息框 + **提交已暂存的更改**(`Ctrl + Enter`) | 写说明，保存到本地仓库 |
| **同步更改** | 先拉取远端、再推送本地，最常用 |
| 底部状态栏分支名 | 新建/切换分支；「提交」视图看历史与回滚 |

**日常节奏**：改代码 → `Ctrl + Shift + B` 验证 → `Ctrl + Shift + G` 暂存 → 填说明提交 → 点「同步更改」。
三个概念：工作区（正在编辑）→ 暂存区（点 `+` 选中的）→ 本地仓库（提交后）→ 远程仓库（同步后）。

分支：点底部 `main` 可新建分支做实验，完成后合并回 `main`。冲突：同步时若提示冲突，在文件里选择保留 `<<<<<<<` / `>>>>>>>` 两边内容、删掉标记，再暂存提交。

---

## 六、GitHub 网页端功能速览

打开 https://github.com/Createne/C-Plus-Plus 。

**顶部导航**：`+` 新建仓库；头像菜单里有 Your repositories（全部仓库）、Your stars、Settings（账号设置/SSH 密钥）；个人主页有仓库列表和绿色贡献方格。

**仓库标签页**：

| 标签 | 用途 |
| --- | --- |
| **Code** | 仓库首页：看文件、README、提交历史，下载代码（最常用） |
| **Issues** | 提 Bug、记待办；可加标签、指派、关闭，个人项目可当待办清单 |
| **Pull requests** | 「先审查、再合并」的流程：分支改完 → 提 PR → 看 diff / 评论 → Merge 到 main（协作核心） |
| **Actions** | 自动化，如每次 push 自动编译检查 C++ 代码 |
| **Projects / Wiki** | 看板式任务管理 / 独立文档站点 |
| **Insights / Security** | 提交与贡献统计 / 安全告警 |
| **Settings** | 改仓库名、公开↔私有、默认分支、协作者、删除仓库（账号设置不在这里） |

**Code 页常用操作**：

- 绿色 **`<> Code`** 按钮：复制 SSH/HTTPS 克隆地址、Download ZIP、Open with VS Code
- 点文件名在线看代码，右上角铅笔图标可**在线编辑**并直接提交
- 分支下拉框切换/新建分支；`Go to file`（按 `t`）快速找文件；`Add file` 上传或新建文件
- 提交次数（如 `5 Commits`）看全部提交历史；文件右上角 `History` 看单文件历史
- 右上角 `Star`（收藏/点赞）、`Watch`（订阅通知）、`Fork`（复制到自己账号改造）

**Releases**（右侧栏）：给某个提交打版本号（如 `v1.0`）打包发布。**HTTPS 多账号**容易串凭据，推荐用 SSH 别名。

---

## 七、命令速查

| 目的 | 命令 |
| --- | --- |
| 状态 / 改动 | `git status` / `git diff` |
| 暂存 / 提交 | `git add .` / `git commit -m "说明"` |
| 上传 / 拉取 | `git push` / `git pull` |
| 仓库根目录 / 远程地址 | `git rev-parse --show-toplevel` / `git remote -v` |
| 改绑 / 添加远程 | `git remote set-url origin 地址` / `git remote add origin 地址` |
| 提交历史 | `git log --oneline` |
| 撤销未暂存修改 | `git restore 文件名` |
| 分支 | `git checkout -b 名字` / `git checkout main` / `git merge 名字` |
| 克隆 | `git clone 地址` |

---

## 八、常见报错

| 现象 | 解决 |
| --- | --- |
| `You have nothing to amend.` | 点了「修正上一次提交」，但没有历史提交。改点「提交已暂存的更改」 |
| `ERROR: Repository not found.` | 远程地址写错、线上仓库没建或没权限；核对 `git remote -v` |
| `This repository moved.` | 用户名大小写不符；`git remote set-url origin git@github.com:Createne/仓库名.git` |
| `Permission denied (publickey)` | 公钥没加成功；检查 https://github.com/settings/ssh/new 后重跑 `ssh -T git@github.com` |
| `Host key verification failed` | 首次未确认指纹；手动跑 `ssh -T git@github.com` 输入 `yes` |
| `[rejected] main -> main (fetch first)` | 线上有本地没有的提交（如建仓库勾了 README）；先 `git pull --rebase origin main` 再 `git push` |
| `remote origin already exists` | 已关联过远程；用 `git remote set-url` 改，不要重复 add |
| 中文文件名显示为 `\345\237\272...` / `LF will be replaced by CRLF` | 均属正常显示/换行转换提示，不影响提交 |

---

## 九、本项目约定

只提交源码与配置：`*.exe`、旧版 Code Runner 生成的无后缀二进制、`.workbuddy/` 均已写进 `.gitignore`。新增示例一次提交一个知识点，说明写清改了什么，方便日后在 Commit 历史里回看与回滚。
