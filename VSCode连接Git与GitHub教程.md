# VS Code 与 GitHub 项目管理教程

面向 Windows + VS Code + Git，结合本机 `C++` 学习仓库的实战配置写成。命令都在 VS Code 集成终端（按 Ctrl + 反引号键打开，默认 PowerShell）执行，也可以全部用界面点选。

---

## 一、本机当前状态（可直接对照）

| 项目 | 当前值 |
| --- | --- |
| VS Code | 1.151.1（自带 Git 集成，不用装 Git 插件） |
| Git | 2.45.1，`C:\Program Files\Git\cmd\git.exe` |
| 提交身份 | `createne` / `3385670387@qq.com` |
| SSH 密钥 | `C:\Users\Lenovo\.ssh\id_ed25519`（私钥）与 `id_ed25519.pub`（公钥） |
| 线上仓库 | https://github.com/Createne/C-Plus-Plus （已推送，分支 `main`） |
| 远程地址 | `git@github.com:Createne/C-Plus-Plus.git` |
| 忽略规则 | 本文件夹 `.gitignore`：忽略 `*.exe`、历史无后缀编译产物、`.workbuddy/` |
| Code Runner | 用户设置已改为输出 `.exe`，不再生成无后缀二进制 |

换电脑或重装系统后，按「二」重新配一次即可。

---

## 二、从零连接 GitHub（只做一次）

### 1. 安装与确认 Git

```powershell
git --version
```

若找不到命令，安装 [Git for Windows](https://git-scm.com/download/win)，一路默认下一步，装完**重启 VS Code**。

### 2. 设置提交身份

```powershell
git config --global user.name "你的GitHub用户名"
git config --global user.email "你的GitHub邮箱"
```

这两项会写进每一次提交记录里。

### 3. 生成 SSH 密钥（推荐，之后免输密码）

```powershell
ssh-keygen -t ed25519 -C "你的GitHub邮箱"
```

- 保存路径：直接回车，用默认 `C:\Users\Lenovo\.ssh\id_ed25519`
- 密钥密码：再连续按**两次回车**不设密码（设了的话每次推送都要输入）

### 4. 把公钥交给 GitHub

```powershell
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub" | Set-Clipboard
```

打开 https://github.com/settings/ssh/new ：Title 填 `Lenovo-PC`，Key type 选 `Authentication key`，在 Key 框 `Ctrl + V` 粘贴（完整一行，以 `ssh-ed25519` 开头、以邮箱结尾），点 **Add SSH key**。

### 5. 验证连通

```powershell
ssh -T git@github.com
```

首次会问是否信任主机，核对指纹为 GitHub 官方的
`SHA256:+DiY3wvvV6TuJJhbpZisF/zLDA0zPMSvHdkr4UvCOqU` 后输入 `yes`。看到

```text
Hi Createne! You've successfully authenticated, but GitHub does not provide shell access.
```

就是成功（末尾"不提供 shell 访问"是正常提示，不是报错）。

> 22 端口被公司网络拦截时，在 `C:\Users\Lenovo\.ssh\config` 写入以下配置改走 443：
>
> ```text
> Host github.com
>   HostName ssh.github.com
>   Port 443
>   User git
> ```

### 6. 备选：HTTPS + Token

不想配 SSH 也可以：GitHub 头像 → `Settings` → `Developer settings` → `Personal access tokens` → `Tokens (classic)`，生成时勾选 `repo`。仓库地址用 `https://github.com/Createne/仓库名.git`，首次推送时用户名填 GitHub 用户名、**密码粘贴 Token**（不是登录密码）。Git 凭据管理器会记住，之后免输。

---

## 三、项目与 GitHub 仓库的关联

### 首次把本地项目传上去

1. GitHub 右上角 `+` → **New repository** → 填仓库名 → 选 Public / Private → **不要勾选 Add a README file / .gitignore / License**（否则首次推送会因远端有文件被拒）→ **Create repository**
2. 复制仓库页面绿色按钮里的 **SSH** 地址，在本地项目文件夹执行：

```powershell
git remote add origin git@github.com:Createne/你的仓库名.git
git push -u origin main
```

`-u` 让本地 `main` 跟踪远端 `main`，以后直接 `git push` 即可。

> 注意 GitHub 用户名大小写（本机账号是 `Createne`）。写成 `createne` 通常也能认证，但推送时可能提示 `This repository moved`，用 `git remote set-url origin git@github.com:Createne/仓库名.git` 改一下即可。

### 换电脑 / 重新下载项目

```powershell
git clone git@github.com:Createne/C-Plus-Plus.git
```

再用 VS Code「文件 → 打开文件夹」打开克隆出的目录，就会自动带上 Git 连接。

---

## 四、同时管理多个项目与多个 GitHub 账号

### 1. 同一个账号下的多个项目：不需要切换 SSH

一把 SSH 密钥对应的是**账号**，不是某一个仓库。只要项目都在 `Createne` 账号下，不管有几个，克隆和推送都用同一把密钥、同样的 `git@github.com:...` 地址，**完全不用切换**：

```powershell
git clone git@github.com:Createne/C-Plus-Plus.git
git clone git@github.com:Createne/另一个项目.git
```

在 VS Code 里，每个项目是一个独立文件夹，各有自己的 `.git`：

- 「文件 → 打开文件夹」切换不同项目
- 想在一个窗口里同时看多个项目：「文件 → 将文件夹添加到工作区」，左侧源代码管理会按仓库分别显示

### 2. 多个 GitHub 账号（如个人 + 公司）：用 SSH 别名切换

只有涉及**不同账号**时才需要切换密钥。做法是生成多把密钥，在 `C:\Users\Lenovo\.ssh\config` 里给同一个 `github.com` 配不同**别名**。

**① 分别生成密钥**（文件名不要重复）

```powershell
ssh-keygen -t ed25519 -f "$env:USERPROFILE\.ssh\id_ed25519_personal" -C "个人邮箱"
ssh-keygen -t ed25519 -f "$env:USERPROFILE\.ssh\id_ed25519_work" -C "公司邮箱"
```

把 `id_ed25519_personal.pub` 添加到个人账号、`id_ed25519_work.pub` 添加到公司账号（入口均为 https://github.com/settings/ssh/new ，操作前先确认当前登录的是哪个账号）。

**② 新建或编辑 `C:\Users\Lenovo\.ssh\config`**（无扩展名）

```text
# 个人账号
Host github-personal
  HostName github.com
  User git
  IdentityFile ~/.ssh/id_ed25519_personal
  IdentitiesOnly yes

# 公司账号
Host github-work
  HostName github.com
  User git
  IdentityFile ~/.ssh/id_ed25519_work
  IdentitiesOnly yes
```

- `Host` 后面是**本地自定义别名**，随便起名；`HostName` 才是真正连接的服务器
- `User git` 固定不要改；`IdentitiesOnly yes` 保证只用指定密钥，不会挨个试错

**③ 分别验证**

```powershell
ssh -T git@github-personal
ssh -T git@github-work
```

应各自显示对应账号的 `Hi 用户名! ... successfully authenticated`。

**④ 克隆或关联仓库时用别名代替 `github.com`**

```powershell
# 新克隆
git clone git@github-personal:Createne/C-Plus-Plus.git
git clone git@github-work:公司用户名/项目.git

# 已有项目切换账号（只改远程地址，不用重新下载）
git remote set-url origin git@github-work:公司用户名/项目.git
```

注意 URL 里 `git@别名:用户名/仓库.git` 中的「用户名」仍写**仓库所属账号**；`github-personal` / `github-work` 只是本地用来选密钥的标签。

**⑤ 给不同仓库设不同提交身份**（避免个人项目误用公司邮箱）

```powershell
cd 项目文件夹
git config user.name "个人用户名"
git config user.email "个人邮箱"
```

**不带 `--global`** 只对当前仓库生效，优先级高于全局配置。公司项目同理再设一次即可。

> 若同时用了第二章的 443 端口绕行，需要把 `Port 443` 写进每个 `Host` 块（或合并写成 `Host github.com github-personal github-work` 共用一段），别名不会自动继承 `Host github.com` 的设置。

### 3. 多项目速查

| 想确认什么 | 命令 |
| --- | --- |
| 当前项目连的是哪个地址/别名 | `git remote -v` |
| 当前别名认证成哪个账号 | `ssh -T git@github-personal` |
| 最近一次提交用的身份 | `git log -1 --format="%an <%ae>"` |
| 当前仓库的身份设置 | `git config user.name` / `git config user.email` |
| 当前仓库根目录是哪个文件夹 | `git rev-parse --show-toplevel` |

### 4. 怎么确认当前项目对应哪个文件夹、哪个线上仓库

项目多起来后，按这三步自查最稳妥：

1. **看 VS Code 左侧「资源管理器」最顶部**：显示的就是当前打开的文件夹名（本例为 `C++`）。若用「将文件夹添加到工作区」打开了多个文件夹，顶部会列出多个根目录，各自的改动会分在对应根目录下。
2. **在集成终端执行两条命令**：

```powershell
git rev-parse --show-toplevel
git remote -v
```

第一条输出这个 Git 仓库的根目录（如 `C:/Users/Lenovo/Desktop/vs/C++`），第二条输出关联的线上地址（如 `git@github.com:Createne/C-Plus-Plus.git`）。两条一对照，就能确定「哪个文件夹 → 哪个 GitHub 仓库」。

3. **对照 GitHub**：地址最后一段 `C-Plus-Plus.git` 就是仓库名，打开 https://github.com/Createne/C-Plus-Plus 核对即可。

几个容易搞混的点：

- 终端提示符（如 `PS C:\Users\Lenovo\Desktop\vs\C++>`）显示的是**终端当前目录**；如果手动 `cd` 去过别处，git 命令就作用于那里的仓库，用 `git rev-parse --show-toplevel` 一锤定音
- 在子目录（如 `1.基础语法`）里执行 git 命令，会自动**向上查找** `.git`，操作的仍是 `C++` 这个仓库
- 判断某文件夹是不是独立 Git 仓库：看里面有没有隐藏的 `.git` 目录，或执行 `git status`（报 `not a git repository` 就不是）
- 多根工作区下提交前，先看「源代码管理」里待提交的改动列在哪个根目录下，底部状态栏的分支名只代表当前活动文件所属仓库

### 5. 切换到另一个项目文件夹后，传的是哪个？

**传的永远是当前打开的那个文件夹里 `.git` 所指向的仓库**，和上一个打开的文件夹无关。具体分三种情况：

| 新文件夹的状态 | 提交/同步会怎样 |
| --- | --- |
| 自带 `.git`（`git clone` 下来的） | 直接传到它自己的 `origin`，最常见也最省心 |
| 没有 `.git`（普通新建文件夹） | 源代码管理会显示「初始化存储库」；必须先 `git init`、建 GitHub 空仓库、关联 `origin`，否则无法推送 |
| 从旧项目**复制**过来、里面还带着旧 `.git` | ⚠️ 会继续传到**旧仓库**！这是"传错项目"最常见的原因，务必先跑 `git remote -v` 核对 |

发现复制来的文件夹指向旧仓库时：若要彻底作为新项目，可删掉该文件夹内的隐藏 `.git` 目录再 `git init`（注意这会丢失该文件夹的本地提交历史）；若只是想换个线上地址，用 `git remote set-url origin 新地址` 即可。

### 6. 一个文件夹一个项目：标准做法

建议约定：**一个项目 = 一个独立文件夹 = 一个 GitHub 仓库 = 各自独立的 `.git` 和 `.gitignore`**，例如：

```text
C:\Users\Lenovo\Desktop\vs\
├── C++\           → github.com/Createne/C-Plus-Plus
├── 另一个项目\     → github.com/Createne/另一个项目
└── ...
```

**做法 A（推荐新手：先建仓库，再克隆）**

1. GitHub 右上角 `+` → **New repository** → 填项目名 → 建一个**空仓库**（不勾 README / LICENSE）
2. 复制 SSH 地址，在准备放项目的父目录执行：

```powershell
cd C:\Users\Lenovo\Desktop\vs
git clone git@github.com:Createne/项目名.git
```

克隆会自动创建「项目名」文件夹，里面已带好 `.git` 和远程地址，不会串到别的项目。

3. VS Code 按 `Ctrl + Shift + N` **新建窗口** → 「文件 → 打开文件夹」选这个新文件夹，之后提交/同步都只作用于它。

**做法 B（先写本地代码，再关联仓库）**

```powershell
cd C:\Users\Lenovo\Desktop\vs\项目名
git init                                      # 或在 VS Code 源代码管理点「初始化存储库」
git remote add origin git@github.com:Createne/项目名.git
git add .
git commit -m "init: 项目初始化"
git push -u origin main
```

> 提醒：VS Code 最好**每个项目单独一个窗口**（`Ctrl + Shift + N`），不要把所有项目都「添加到工作区」后笼统地点提交，那样容易分不清改动属于哪个仓库。每次切换项目后，顺手跑 `git rev-parse --show-toplevel` 和 `git remote -v` 确认一下，就不会传错。

### 7. 多个本地文件夹 ↔ 多个 GitHub 仓库：如何一一对应

对应关系不用另外记，它保存在**每个项目文件夹内隐藏的 `.git\config`** 里：

```text
[remote "origin"]
    url = git@github.com:Createne/C-Plus-Plus.git
```

一个文件夹的 `.git` 只记一个 `origin`，所以「一个文件夹一个项目」天然成立。

**一次性列出本机所有项目对应的仓库**（PowerShell 中把路径换成你放项目的父目录）：

```powershell
Get-ChildItem "C:\Users\Lenovo\Desktop\vs" -Directory | ForEach-Object {
    if (Test-Path (Join-Path $_.FullName ".git")) {
        $url = git -C $_.FullName remote get-url origin 2>$null
        "{0,-24} -> {1}" -f $_.Name, $url
    } else {
        "{0,-24} -> (未初始化 Git)" -f $_.Name
    }
}
```

再打开 https://github.com/Createne?tab=repositories 对照，就能一眼看出哪些已配对、哪些还没连上。

**给某个文件夹指定或更正对应仓库**：

| 本地状态 | 操作 |
| --- | --- |
| 有 `.git`，但 remote 指错仓库 | `git remote set-url origin git@github.com:Createne/正确仓库.git` |
| 有 `.git`，但没有 origin | `git remote add origin git@github.com:Createne/仓库名.git` |
| 没有 `.git` | 推荐先建空仓库再 `git clone`；或在文件夹内 `git init` 后按上面添加 origin |

> 若本地已有提交、线上仓库也有提交（如建仓库时勾了 README），首次 `git push` 会被拒绝：先执行 `git pull --rebase origin main` 合并两边历史，或把本地文件复制进 `git clone` 出来的文件夹再提交。

改完后再跑一次列出命令确认。以后在 VS Code 打开哪个文件夹，提交/同步就只会作用于它 `.git` 里记着的那个仓库。

### 8. 本地已有新项目，GitHub 上还没建仓库：完整上传步骤

以 `C:\Users\Lenovo\Desktop\vs\linux` 为例（本地已有文件、线上还没有仓库）：

**第 1 步：确认文件夹是干净的独立项目**

在 VS Code 打开该文件夹，终端执行：

```powershell
git rev-parse --show-toplevel
```

- 报 `not a git repository`：正常，说明还没初始化，继续下一步
- 输出的是**别的文件夹**路径：说明这个项目嵌在某个父仓库里，直接提交会传进父仓库；应把文件夹挪到父仓库外面，或在父仓库 `.gitignore` 里忽略它

有编译产物就先建 `.gitignore`（如 `*.exe`），避免传二进制。

**第 2 步：初始化并做第一次本地提交**

```powershell
git init
git branch -M main
git add .
git commit -m "init: 项目初始化"
```

`git branch -M main` 把默认分支统一改名为 `main`；第一次提交完全在本机，还没联网。

**第 3 步：去 GitHub 建一个空仓库**

右上角 `+` → **New repository** → Repository name 建议与文件夹同名（如 `linux`）→ 选 Public / Private → **不要勾选 Add a README file、Add a .gitignore、License**（保证是空仓库，否则首次推送会被拒）→ **Create repository**。

**第 4 步：关联并推送**

复制仓库页面绿色 `<> Code` 按钮里的 SSH 地址，回到项目文件夹执行：

```powershell
git remote add origin git@github.com:Createne/项目名.git
git push -u origin main
```

刷新 GitHub 页面，文件就都上去了。以后改代码只需「提交已暂存的更改 → 同步更改」。

> **更省事的替代路线**（适合文件夹还是空的、或愿意先建仓库）：先在 GitHub 建空仓库 → `git clone git@github.com:Createne/项目名.git` → 把代码复制进克隆出的文件夹 → `git add .` → `git commit -m "init: ..."` → `git push`。这样 `.git`、`main` 分支和远程地址都是自动配好的，不会出分支名或历史冲突问题。
>
> **如果第 3 步不小心勾了 README**：首次 push 会报 `rejected`，执行 `git pull --rebase origin main` 再 `git push` 即可。

---

HTTPS 方式在多账号下容易串凭据（Windows 凭据管理器按主机保存），多账号更推荐 SSH 别名。

---

## 五、在 VS Code 里管理代码

按 `Ctrl + Shift + G`（或点左侧「源代码管理」图标），这是日常主要操作界面：

| 界面元素 | 作用 |
| --- | --- |
| **更改** 列表 | 所有被修改/新增/删除的文件；点文件名打开红绿差异对比（红=删、绿=增） |
| 文件旁 `+` / `-` | 暂存 / 放弃这个文件；上方「更改」旁的 `+` 可一键全暂存 |
| 消息输入框 | 写本次提交说明，例如 `新增 STL vector 示例`、`修复输入提示` |
| **提交已暂存的更改**（✔，`Ctrl + Enter`） | 把暂存区内容保存为一个本地提交 |
| **同步更改** | 一键「先拉取远端、再推送本地」，最常用 |
| 拉取 / 推送 / 更多操作 | 点 `...` 菜单可单独 Pull、Push、Fetch、修正上一次提交、清理未跟踪文件 |
| 底部状态栏分支名 | 点击可新建分支、切换分支 |
| 「提交」视图 | 按时间看每次提交的说明、改动文件与具体 diff，右键可回滚 |

### 推荐的新手节奏

```text
改代码 → Ctrl+Shift+B 运行验证 → Ctrl+Shift+G → 全选暂存 → 写一句说明 → 提交已暂存的更改 → 同步更改
```

三个核心概念，分清就不会乱：

- **工作区**：你正在编辑的文件夹
- **暂存区**：点 `+` 后选中的改动，决定「这次提交包含哪些文件」
- **本地仓库 / 远程仓库**：提交先保存在本机；点「同步更改」才上传到 GitHub

### 分支与冲突（用到再学）

- **分支**：从 `main` 分出一条独立线做实验，不影响主线。点底部 `main` → `+ 新建分支`，改完提交后可在「... → 分支 → 合并分支」合回 `main`
- **冲突**：两个人改了同一行、或网页和本地同时改了同一文件，同步时会提示冲突。打开冲突文件，VS Code 会用 `<<<<<<<` / `=======` / `>>>>>>>` 标出两边内容，选择保留哪边、删掉标记，再暂存并提交即可

---

## 六、GitHub 网页端怎么用（各功能一览）

浏览器打开你的仓库：**https://github.com/Createne/C-Plus-Plus**

### 5.1 顶部导航栏

| 位置 | 功能 |
| --- | --- |
| 右上角 `+` | 新建仓库（New repository）、新建 Gist；下拉还能邀请协作者 |
| 头像菜单 | **Your repositories**（我的全部仓库）、**Your stars**（收藏）、**Settings**（账号设置，含 SSH keys）、Sign out |
| 顶部搜索框 | 搜仓库、代码、用户、Issue，支持 `repo: Createne/C-Plus-Plus` 这类筛选 |

个人主页（https://github.com/Createne）能看到仓库列表、置顶仓库和绿色的**贡献方格**（每天提交次数）。

### 5.2 仓库顶部标签页

| 标签 | 大致用途 | 你现在需要吗 |
| --- | --- | --- |
| **Code** | 仓库首页：看文件、下载代码、看 README、看提交历史 | ✅ 最常用 |
| **Issues** | 提 Bug、记待办、讨论具体问题；可加标签、指派、关闭 | 个人项目可当待办清单用 |
| **Pull requests** | 合并代码前的审查与讨论（多人协作核心功能） | 暂不用，了解即可 |
| **Actions** | 自动化流水线，如每次 push 自动编译检查 C++ 代码 | 进阶可配 |
| **Projects** | 看板式的项目任务管理（To Do / In Progress / Done） | 进阶 |
| **Wiki** | 给仓库写独立文档站点 | 进阶 |
| **Security** | 依赖漏洞告警、密钥扫描等安全设置 | 暂不用 |
| **Insights** | 提交趋势、贡献者统计、代码频率图 | 看看统计 |
| **Settings** | 仓库设置：改名、公开/私有、默认分支、删除仓库、协作者 | 需要改设置时 |

### 5.3 Code 页面（最常看的一页）

- **文件列表与目录**：点文件夹进入子目录，点 `.cpp` 可直接在浏览器看代码；右上角铅笔图标可**在线编辑**并直接提交，适合临时改一两个字符
- **绿色 `<> Code` 按钮**：
  - `Local` → `SSH` / `HTTPS`：复制克隆地址，配合 `git clone`
  - `Download ZIP`：不装 Git 也能下载整份代码压缩包
  - `Open with VS Code`：本地装了 VS Code 时直接打开
- **分支切换下拉框**（默认 `main`）：可切换/新建分支、查看标签（Tags）
- **`Go to file`**（或按 `t`）：输入文件名快速定位，文件多时很好用
- **`Add file`** → `Upload files`：直接把文件拖进网页上传；`Create new file` 可在线新建文件
- **README.md**：自动渲染显示在文件列表下方，是仓库的「首页介绍」
- **提交次数**（如 `4 Commits`）：点进去看每次提交说明、时间和改动 diff；点文件右上角的 `History` 看单个文件的修改历史
- **Star / Watch / Fork**（右上角）：
  - `Star` ≈ 收藏/点赞；`Watch` = 订阅更新通知
  - `Fork` = 把别人的仓库复制到自己账号下再改造

### 5.4 Issues（问题与待办）

点 **Issues → New issue** 可写标题和正文，例如「补一个栈和队列示例」「第 3 个示例中文乱码」。可加 `bug` / `enhancement` 等标签、指派给某人、用 `Close issue` 关闭。个人学习项目把它当待办清单很好用。

### 5.5 Pull Requests（合并请求）

多人协作或给开源项目贡献代码时的标准流程：

```text
从 main 新建分支 → 修改并提交 → push 到 GitHub → 点 "Compare & pull request"
→ 填说明、查看两边 diff → Create pull request → 别人 Review / 评论 → Merge pull request 合入 main
```

自己一个人用不到，但要知道它是「先审查、再合并」的机制，不是直接改主线。

### 5.6 Releases 与 Actions（进阶了解）

- **Releases**（右侧栏）：给某个提交打上版本号（如 `v1.0`），打包发布，别人可以下载稳定版源码
- **Actions**：写 `.github/workflows/*.yml`，实现 push 后自动编译所有 `.cpp`、跑测试等，相当于免费的云端构建机

### 5.7 Settings（仓库设置常用项）

| 设置项 | 说明 |
| --- | --- |
| Repository name | 改仓库名（地址会跟着变，本地需 `git remote set-url` 同步） |
| Public / Private | 公开或私有切换（私有仅自己和协作者可见） |
| Default branch | 默认分支名（本仓库为 `main`） |
| Collaborators | 邀请别人一起提交代码 |
| Danger Zone → Delete repository | 删除仓库（不可逆，谨慎） |

账号级设置（SSH 密钥、Token、头像、双因素认证）在头像 → `Settings` 里，不是仓库的 Settings。

---

## 七、两种典型工作流

**个人学习项目（你现在的用法）**

```text
VS Code 写代码 → 本地提交 → 点「同步更改」→ GitHub 上就有了
GitHub 上改 README 或传文件 → VS Code 点「同步更改」拉回本地
```

**多人协作项目**

```text
先 git pull 拉最新 → 新建分支改代码 → 提交并 push 分支
→ 在 GitHub 提 Pull Request → 审查通过后 Merge 到 main → 本地切回 main 再 pull
```

---

## 八、常用命令速查

| 目的 | 命令 |
| --- | --- |
| 查看状态 | `git status` |
| 暂存全部改动 | `git add .` |
| 提交 | `git commit -m "说明"` |
| 上传 | `git push` |
| 拉取 | `git pull` |
| 查看提交历史 | `git log --oneline` |
| 看未暂存的改动 | `git diff` |
| 撤销某个文件未暂存的修改 | `git restore 文件名` |
| 新建并切换分支 | `git checkout -b 分支名` |
| 切回 main | `git checkout main` |
| 合并分支 | `git merge 分支名` |
| 查看/修改远程地址 | `git remote -v` / `git remote set-url origin 地址` |
| 克隆仓库 | `git clone 地址` |

---

## 九、常见报错与处理

| 现象 | 原因与解决 |
| --- | --- |
| `Git: fatal: You have nothing to amend.` | 点了「修正上一次提交」但还没有任何提交。点「取消」，改点「提交已暂存的更改」 |
| `ERROR: Repository not found.` | 远程地址写错、仓库还没建或没权限。核对 `git remote -v` 与 GitHub 上的仓库名 |
| `remote: This repository moved.` | 用户名大小写与仓库实际所有者不一致。用 `git remote set-url origin git@github.com:Createne/仓库名.git` 修正 |
| `Permission denied (publickey)` | 公钥没添加成功。检查 https://github.com/settings/ssh/new 的公钥，再跑 `ssh -T git@github.com` |
| `Host key verification failed` | 首次连接没确认指纹。手动跑一次 `ssh -T git@github.com` 并输入 `yes` |
| `! [rejected] main -> main (fetch first)` | GitHub 上有本地没有的提交。先 `git pull --rebase origin main` 再 `git push` |
| `fatal: remote origin already exists` | 已经关联过远程。用 `git remote set-url origin 地址` 修改，不要重复 add |
| 每次都让我输密码 | 用的是 HTTPS。改 SSH，或确认 `git config credential.helper` 为 `manager` |
| 编译产物总出现在待提交列表 | 补进 `.gitignore`，再执行 `git rm --cached 文件名`（只取消暂存，磁盘文件不删） |
| 中文文件名显示为 `\345\237\272...` | 只是 Git 默认转义显示。用 `git -c core.quotepath=false status` 可看中文 |
| `LF will be replaced by CRLF` | Windows 换行符自动转换提示，不影响提交，可忽略 |

---

## 十、本项目的两个约定

1. **只提交源码与配置**：`Ctrl + Shift + B` 生成的 `.exe`、旧版 Code Runner 留下的无后缀二进制、`.workbuddy/` 都已写进 `.gitignore`，不用手动删也不会被上传。
2. **提交粒度小而清晰**：代码按 `1.基础语法` ～ `9.文件与异常` 分类，每份 `.cpp` 独立可运行。建议一次提交一个知识点，说明写清改了什么，以后在 GitHub 的 Commit 历史里回看和回滚都方便。
