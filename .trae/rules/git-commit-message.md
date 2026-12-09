---
alwaysApply: true
scene: git_message
---
用中文写git commit message
# Git Commit Message 书写规范

## 一、核心目标

让未来的自己和同事能快速理解：**这次改了什么、为什么改**。

业界最广泛采用的规范是 **Conventional Commits**。

---

## 二、基本结构

```
<type>(<scope>): <subject>
<空行>
<body>
<空行>
<footer>
```

| 部分 | 是否必填 | 说明 |
|---|---|---|
| `type` | 必填 | 改动类型 |
| `scope` | 可选 | 影响范围 |
| `subject` | 必填 | 一句话概括 |
| `body` | 可选 | 详细说明 |
| `footer` | 可选 | 关联 issue、BREAKING CHANGE 等 |

---

## 三、type 常用取值

| type | 含义 |
|---|---|
| `feat` | 新功能 |
| `fix` | 修 bug |
| `docs` | 只改文档 |
| `style` | 格式调整（不影响逻辑） |
| `refactor` | 重构（既非新功能也非修 bug） |
| `perf` | 性能优化 |
| `test` | 增删改测试 |
| `build` | 构建系统或依赖变更 |
| `ci` | CI 配置变更 |
| `chore` | 杂项（不修改 src 或 test） |
| `revert` | 回滚某次提交 |

---

## 四、示例

### 1. 简单改动

```
fix(auth): 修复 token 过期后未跳转登录页的问题
```

### 2. 带 body 说明原因

```
fix(order): 修复并发下单导致库存超卖

原逻辑在扣减库存前未加行锁，高并发下多个请求读到同一库存值。
改为使用 SELECT ... FOR UPDATE 加锁，并在事务内完成校验与扣减。

Closes #128
```

### 3. 破坏性变更

```
feat(api)!: 移除 v1 用户接口

BREAKING CHANGE: /api/v1/user 已删除，请迁移至 /api/v2/user
```

---

## 五、实用原则

1. **subject 用祈使句、不加句号**，控制在 50 字符左右。  
   写「修复登录 bug」而不是「修复了登录 bug。」
2. **一次提交只做一件事**。把重构和功能混在一起，review 和回滚都会很痛苦。
3. **body 回答「为什么」，而不是「做了什么」**。  
   diff 已经说明了改了什么，body 应该解释动机、权衡、被否决的方案。
4. **关联 issue**：用 `Closes #123` / `Fixes #123`，合并时可自动关闭 issue。
5. **中英文保持一致**，团队统一即可，不必强求英文。

---

## 六、推荐工具

| 工具 | 作用 |
|---|---|
| commitlint + husky | 提交时校验格式，防止手滑 |
| commitizen (`cz`) | 交互式生成规范 message |
| standard-version / semantic-release | 根据 commit 自动生成 changelog 和版本号 |

---

## 七、落地建议

团队刚开始推行时，建议先从 **「type + subject」** 这个最小规范做起，body 按需写。  
不要一上来就要求全套格式，否则容易流于形式。