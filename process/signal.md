## 信号  

* 信号的目的：用来通信
* 本质上是int型数字编号（事先定义好的）
* kill -l 查看各种信号  

```
    signal(SIGQUIT, exit);
    struct sigaction act = {0};
    act.sa_handler = handler;
    sigaction(SIGTERM, &act, NULL);
```

