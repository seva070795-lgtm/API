<!DOCTYPE html>
<html lang="ru">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no" />
  <title>AI API Арбитраж: Симулятор скупа</title>
  <script src="https://cdn.tailwindcss.com"></script>
  <link href="https://fonts.googleapis.com/css2?family=JetBrains+Mono:wght@400;600;700;800&family=Inter:wght@400;500;600;700&display=swap" rel="stylesheet">
  <style>
    :root {
      --bg-dark: #070b14;
      --panel: #0f172a;
      --panel-light: #1e293b;
      --neon-cyan: #00f0ff;
      --neon-green: #10b981;
      --neon-amber: #f59e0b;
      --neon-red: #ef4444;
    }

    * {
      box-sizing: border-box;
      -webkit-tap-highlight-color: transparent;
    }

    body {
      background-color: var(--bg-dark);
      background-image:
        radial-gradient(circle at 15% 15%, rgba(0, 240, 255, 0.06) 0%, transparent 40%),
        radial-gradient(circle at 85% 80%, rgba(16, 185, 129, 0.06) 0%, transparent 40%);
      color: #e2e8f0;
      font-family: 'Inter', sans-serif;
      min-height: 100vh;
      margin: 0;
      padding: 12px;
      display: flex;
      justify-content: center;
    }

    .mono {
      font-family: 'JetBrains Mono', monospace;
    }

    .cyber-card {
      background: rgba(15, 23, 42, 0.9);
      border: 1px solid rgba(56, 189, 248, 0.18);
      border-radius: 14px;
      box-shadow: 0 8px 30px rgba(0, 0, 0, 0.45);
      backdrop-filter: blur(8px);
    }

    .btn-cyber {
      transition: all 0.15s ease;
      position: relative;
      overflow: hidden;
    }

    .btn-cyber:active:not(:disabled) {
      transform: scale(0.97);
    }

    .btn-cyber:disabled {
      opacity: 0.4;
      cursor: not-allowed;
    }

    .pulse-dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      background: #10b981;
      box-shadow: 0 0 8px #10b981;
      animation: pulse 1.8s infinite;
    }

    @keyframes pulse {
      0%, 100% { opacity: 1; transform: scale(1); }
      50% { opacity: 0.4; transform: scale(0.85); }
    }

    /* Кастомный скроллбар для логов */
    .log-scroll::-webkit-scrollbar {
      width: 5px;
    }
    .log-scroll::-webkit-scrollbar-track {
      background: #0b1120;
      border-radius: 4px;
    }
    .log-scroll::-webkit-scrollbar-thumb {
      background: #334155;
      border-radius: 4px;
    }
  </style>
</head>
<body>
  <div class="w-full max-w-[760px] flex flex-col gap-3 pb-6">

    <!-- Заголовок и статус -->
    <header class="cyber-card p-3.5 flex items-center justify-between">
      <div class="flex items-center gap-2.5">
        <div class="pulse-dot"></div>
        <div>
          <h1 class="text-sm sm:text-base font-bold tracking-wide text-white mono">
            AI API АРБИТРАЖ <span class="text-cyan-400">v1.0</span>
          </h1>
          <p class="text-[11px] text-slate-400">Симулятор перераспределения вычислительных ресурсов</p>
        </div>
      </div>
      <div class="flex items-center gap-3">
        <button onclick="openManualModal()" class="btn-cyber bg-slate-800 hover:bg-slate-700 border border-cyan-500/40 text-cyan-300 text-xs font-bold px-3 py-1.5 rounded-xl mono">
          📖 Мануал
        </button>
        <div class="text-right mono">
          <div id="hud-time" class="text-xs sm:text-sm font-bold text-cyan-300">День 1 • 09:00</div>
          <div id="hud-rep" class="text-[11px] text-emerald-400">Репутация: 100%</div>
        </div>
      </div>
    </header>

    <!-- Верхний HUD -->
    <section class="grid grid-cols-2 sm:grid-cols-4 gap-2.5">
      <div class="cyber-card p-3 flex items-center justify-between gap-2">
        <div>
          <div class="text-[11px] text-slate-400 uppercase tracking-wider">Баланс</div>
          <div id="hud-balance" class="text-lg sm:text-xl font-extrabold text-white mono mt-0.5">$0.00</div>
        </div>
        <button onclick="openDepositModal()" title="Пополнить баланс" class="btn-cyber w-9 h-9 rounded-xl bg-cyan-500/20 hover:bg-cyan-500/35 border border-cyan-400/50 text-cyan-300 text-lg font-bold flex items-center justify-center shrink-0 mono">
          +
        </button>
      </div>
      <div class="cyber-card p-3">
        <div class="text-[11px] text-slate-400 uppercase tracking-wider">Чистая прибыль</div>
        <div id="hud-profit" class="text-lg sm:text-xl font-extrabold text-emerald-400 mono mt-0.5">$0.00</div>
      </div>
      <div class="cyber-card p-3">
        <div class="flex justify-between items-center">
          <span class="text-[11px] text-slate-400 uppercase tracking-wider">Цель: $2,000</span>
          <span id="hud-goal-pct" class="text-[11px] font-bold text-cyan-400 mono">0%</span>
        </div>
        <div class="w-full bg-slate-800 h-2 rounded-full mt-2 overflow-hidden">
          <div id="hud-goal-bar" class="bg-gradient-to-r from-cyan-500 to-emerald-400 h-full transition-all duration-300" style="width: 0%"></div>
        </div>
      </div>
      <div class="cyber-card p-3">
        <div class="flex justify-between items-center">
          <span class="text-[11px] text-slate-400 uppercase tracking-wider">Риск бана</span>
          <span id="hud-ban-text" class="text-xs font-bold text-emerald-400 mono">0%</span>
        </div>
        <div class="w-full bg-slate-800 h-2 rounded-full mt-2 overflow-hidden">
          <div id="hud-ban-bar" class="bg-emerald-500 h-full transition-all duration-300" style="width: 0%"></div>
        </div>
      </div>
    </section>

    <!-- Баннер рыночного события -->
    <section id="event-banner" class="cyber-card p-3 border-amber-500/40 bg-amber-950/20 hidden">
      <div class="flex items-center gap-2.5">
        <span class="text-lg">⚡</span>
        <div>
          <div id="event-title" class="text-xs font-bold text-amber-300 uppercase tracking-wide">Рыночное событие</div>
          <div id="event-desc" class="text-xs text-slate-300 mt-0.5">Описание события</div>
        </div>
      </div>
    </section>

    <!-- Инвентарь и управление временем -->
    <section class="cyber-card p-3.5 flex flex-col sm:flex-row sm:items-center justify-between gap-3">
      <div>
        <div class="text-[11px] text-slate-400 uppercase tracking-wider mb-1.5">Ключи на руках (Инвентарь)</div>
        <div class="flex flex-wrap gap-2 mono text-xs">
          <span class="bg-slate-800/90 border border-slate-700 px-2.5 py-1 rounded-lg">
            Opus 1M: <strong id="inv-opus" class="text-cyan-400">0</strong>
          </span>
          <span class="bg-slate-800/90 border border-slate-700 px-2.5 py-1 rounded-lg">
            GPT: <strong id="inv-gpt" class="text-emerald-400">0</strong>
          </span>
          <span class="bg-slate-800/90 border border-slate-700 px-2.5 py-1 rounded-lg">
            DeepSeek: <strong id="inv-ds" class="text-purple-400">0</strong>
          </span>
        </div>
      </div>

      <div class="flex gap-2">
        <button onclick="advanceTime(1)" class="btn-cyber flex-1 sm:flex-none bg-cyan-500/15 hover:bg-cyan-500/25 border border-cyan-500/40 text-cyan-300 text-xs font-bold px-3.5 py-2.5 rounded-xl mono">
          +1 час
        </button>
        <button onclick="nextDay()" class="btn-cyber flex-1 sm:flex-none bg-indigo-500/20 hover:bg-indigo-500/30 border border-indigo-400/40 text-indigo-200 text-xs font-bold px-3.5 py-2.5 rounded-xl mono">
          След. день ⏭
        </button>
      </div>
    </section>

    <!-- Основные разделы: Закупка и Скупщики -->
    <div class="grid grid-cols-1 md:grid-cols-2 gap-3">

      <!-- 1. ЗАКУПКА (Sources) -->
      <section class="cyber-card p-3.5 flex flex-col gap-3">
        <div class="flex items-center justify-between border-b border-slate-800 pb-2">
          <h2 class="text-sm font-bold text-white uppercase tracking-wider">1. Закупка (Sources)</h2>
          <span class="text-[11px] text-slate-400">1M токенов</span>
        </div>

        <!-- Шоп (LONG$LAND) -->
        <div class="bg-slate-900/80 border border-slate-800 rounded-xl p-3">
          <div class="flex justify-between items-center mb-2">
            <div>
              <div class="text-xs font-bold text-cyan-300">Шоп (LONG$LAND)</div>
              <div class="text-[11px] text-slate-400">Всегда в наличии • Быстрый доступ</div>
            </div>
            <span class="text-[10px] bg-emerald-500/15 text-emerald-400 px-2 py-0.5 rounded-full font-semibold">В наличии</span>
          </div>

          <div class="space-y-2 mt-2.5">
            <!-- Opus -->
            <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg">
              <div>
                <div class="text-xs font-semibold text-white">Opus (Claude Code)</div>
                <div class="text-[11px] text-cyan-400 mono" id="price-shop-opus">$10.50 / шт</div>
              </div>
              <div class="flex gap-1.5">
                <button onclick="buyKey('shop', 'opus', 1)" class="btn-cyber bg-cyan-600 hover:bg-cyan-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+1</button>
                <button onclick="buyKey('shop', 'opus', 5)" class="btn-cyber bg-cyan-700/80 hover:bg-cyan-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+5</button>
              </div>
            </div>

            <!-- GPT -->
            <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg">
              <div>
                <div class="text-xs font-semibold text-white">GPT-4o / o1</div>
                <div class="text-[11px] text-emerald-400 mono" id="price-shop-gpt">$7.80 / шт</div>
              </div>
              <div class="flex gap-1.5">
                <button onclick="buyKey('shop', 'gpt', 1)" class="btn-cyber bg-emerald-600 hover:bg-emerald-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+1</button>
                <button onclick="buyKey('shop', 'gpt', 5)" class="btn-cyber bg-emerald-700/80 hover:bg-emerald-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+5</button>
              </div>
            </div>

            <!-- DeepSeek -->
            <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg">
              <div>
                <div class="text-xs font-semibold text-white">DeepSeek R1</div>
                <div class="text-[11px] text-purple-400 mono" id="price-shop-ds">$4.50 / шт</div>
              </div>
              <div class="flex gap-1.5">
                <button onclick="buyKey('shop', 'ds', 1)" class="btn-cyber bg-purple-600 hover:bg-purple-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+1</button>
                <button onclick="buyKey('shop', 'ds', 5)" class="btn-cyber bg-purple-700/80 hover:bg-purple-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+5</button>
              </div>
            </div>
          </div>
        </div>

        <!-- Селлер (Опт от 5 шт) -->
        <div class="bg-slate-900/80 border border-slate-800 rounded-xl p-3">
          <div class="flex justify-between items-center mb-2">
            <div>
              <div class="text-xs font-bold text-amber-300">Селлер (Опт от 5 шт)</div>
              <div class="text-[11px] text-slate-400">Прямой доступ • Скидка на объём</div>
            </div>
            <span id="seller-status" class="text-[10px] bg-emerald-500/15 text-emerald-400 px-2 py-0.5 rounded-full font-semibold">В наличии</span>
          </div>

          <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg mt-2">
            <div>
              <div class="text-xs font-semibold text-white">Opus 1M (Опт)</div>
              <div class="text-[11px] text-amber-400 mono" id="price-seller-opus">$9.00 / шт</div>
            </div>
            <div class="flex gap-1.5">
              <button id="btn-seller-5" onclick="buyKey('seller', 'opus', 5)" class="btn-cyber bg-amber-600 hover:bg-amber-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+5</button>
              <button id="btn-seller-10" onclick="buyKey('seller', 'opus', 10)" class="btn-cyber bg-amber-700/80 hover:bg-amber-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">+10</button>
            </div>
          </div>
        </div>
      </section>

      <!-- 2. СКУПЩИКИ (Buyers) -->
      <section class="cyber-card p-3.5 flex flex-col gap-3">
        <div class="flex items-center justify-between border-b border-slate-800 pb-2">
          <h2 class="text-sm font-bold text-white uppercase tracking-wider">2. Скупщики (Buyers)</h2>
          <button id="btn-multi" onclick="toggleMultiAccount()" class="btn-cyber text-[11px] font-bold px-2.5 py-1 rounded-lg border border-slate-700 bg-slate-800 text-slate-300">
            Мультиакк: ВЫКЛ
          </button>
        </div>

        <!-- Скуп №1 -->
        <div class="bg-slate-900/80 border border-slate-800 rounded-xl p-3">
          <div class="flex justify-between items-start mb-2">
            <div>
              <div class="text-xs font-bold text-emerald-300">Скуп №1 (GPT, Opus)</div>
              <div class="text-[11px] text-slate-400">Обработка: <strong class="text-white">1 час</strong> • Быстрые выплаты</div>
            </div>
            <div class="text-right mono">
              <div class="text-[11px] text-slate-300">Лимит: <span id="limit-b1" class="text-cyan-400 font-bold">0/25</span></div>
            </div>
          </div>

          <div class="space-y-2 mt-2">
            <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg">
              <div>
                <div class="text-xs font-semibold text-white">Продать Opus</div>
                <div class="text-[11px] text-emerald-400 mono" id="buy-b1-opus">Платит: $13.00</div>
              </div>
              <div class="flex gap-1.5">
                <button onclick="sellToBuyer(1, 'opus', 1)" class="btn-cyber bg-emerald-600 hover:bg-emerald-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">1</button>
                <button onclick="sellToBuyer(1, 'opus', 5)" class="btn-cyber bg-emerald-700/80 hover:bg-emerald-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">5</button>
                <button onclick="sellAllToBuyer(1, 'opus')" class="btn-cyber bg-slate-700 hover:bg-slate-600 text-white text-xs font-bold px-2 py-1.5 rounded-lg mono">Все</button>
              </div>
            </div>

            <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg">
              <div>
                <div class="text-xs font-semibold text-white">Продать GPT</div>
                <div class="text-[11px] text-emerald-400 mono" id="buy-b1-gpt">Платит: $9.80</div>
              </div>
              <div class="flex gap-1.5">
                <button onclick="sellToBuyer(1, 'gpt', 1)" class="btn-cyber bg-emerald-600 hover:bg-emerald-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">1</button>
                <button onclick="sellToBuyer(1, 'gpt', 5)" class="btn-cyber bg-emerald-700/80 hover:bg-emerald-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">5</button>
                <button onclick="sellAllToBuyer(1, 'gpt')" class="btn-cyber bg-slate-700 hover:bg-slate-600 text-white text-xs font-bold px-2 py-1.5 rounded-lg mono">Все</button>
              </div>
            </div>
          </div>
        </div>

        <!-- Скуп №2 -->
        <div class="bg-slate-900/80 border border-slate-800 rounded-xl p-3">
          <div class="flex justify-between items-start mb-2">
            <div>
              <div class="text-xs font-bold text-purple-300">Скуп №2 (Все модели)</div>
              <div class="text-[11px] text-slate-400">Обработка: <strong class="text-white">2 часа</strong> • Большой объём</div>
            </div>
            <div class="text-right mono">
              <div class="text-[11px] text-slate-300">Лимит: <span id="limit-b2" class="text-cyan-400 font-bold">0/40</span></div>
            </div>
          </div>

          <div class="space-y-2 mt-2">
            <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg">
              <div>
                <div class="text-xs font-semibold text-white">Продать Opus</div>
                <div class="text-[11px] text-emerald-400 mono" id="buy-b2-opus">Платит: $12.60</div>
              </div>
              <div class="flex gap-1.5">
                <button onclick="sellToBuyer(2, 'opus', 1)" class="btn-cyber bg-purple-600 hover:bg-purple-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">1</button>
                <button onclick="sellToBuyer(2, 'opus', 5)" class="btn-cyber bg-purple-700/80 hover:bg-purple-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">5</button>
                <button onclick="sellAllToBuyer(2, 'opus')" class="btn-cyber bg-slate-700 hover:bg-slate-600 text-white text-xs font-bold px-2 py-1.5 rounded-lg mono">Все</button>
              </div>
            </div>

            <div class="flex items-center justify-between bg-slate-800/60 p-2 rounded-lg">
              <div>
                <div class="text-xs font-semibold text-white">Продать DeepSeek</div>
                <div class="text-[11px] text-emerald-400 mono" id="buy-b2-ds">Платит: $6.20</div>
              </div>
              <div class="flex gap-1.5">
                <button onclick="sellToBuyer(2, 'ds', 1)" class="btn-cyber bg-purple-600 hover:bg-purple-500 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">1</button>
                <button onclick="sellToBuyer(2, 'ds', 5)" class="btn-cyber bg-purple-700/80 hover:bg-purple-600 text-white text-xs font-bold px-2.5 py-1.5 rounded-lg mono">5</button>
                <button onclick="sellAllToBuyer(2, 'ds')" class="btn-cyber bg-slate-700 hover:bg-slate-600 text-white text-xs font-bold px-2 py-1.5 rounded-lg mono">Все</button>
              </div>
            </div>
          </div>
        </div>
      </section>
    </div>

    <!-- Очередь обработки (Active Orders) -->
    <section class="cyber-card p-3.5">
      <div class="flex items-center justify-between mb-2">
        <h2 class="text-xs font-bold text-white uppercase tracking-wider">Очередь обработки у скупщиков</h2>
        <span id="queue-count" class="text-xs text-cyan-400 mono font-bold">0 активных</span>
      </div>
      <div id="queue-list" class="space-y-2 text-xs text-slate-400">
        Нет активных заявок. Купите ключи и отправьте их скупщику.
      </div>
    </section>

    <!-- Лента логов -->
    <section class="cyber-card p-3.5">
      <div class="flex items-center justify-between mb-2">
        <h2 class="text-xs font-bold text-white uppercase tracking-wider">Терминал / Лог операций</h2>
        <button onclick="resetGame()" class="text-[11px] text-slate-400 hover:text-white underline">Сброс игры</button>
      </div>
      <div id="log-feed" class="log-scroll h-36 overflow-y-auto space-y-1.5 text-xs mono pr-1"></div>
    </section>

  </div>

  <!-- Модальное окно конца игры / победы -->
  <div id="modal-overlay" class="fixed inset-0 bg-black/80 backdrop-blur-sm hidden items-center justify-center p-4 z-50">
    <div class="cyber-card max-w-sm w-full p-5 text-center border-cyan-500/40">
      <div id="modal-icon" class="text-4xl mb-2">🏆</div>
      <h3 id="modal-title" class="text-lg font-extrabold text-white mb-1">Цель достигнута!</h3>
      <p id="modal-desc" class="text-xs text-slate-300 mb-4 leading-relaxed">Вы успешно заработали $2,000 чистыми на арбитраже AI API.</p>
      <button onclick="resetGame()" class="btn-cyber w-full bg-cyan-500 hover:bg-cyan-400 text-slate-950 font-bold py-2.5 rounded-xl text-sm">
        Начать заново
      </button>
    </div>
  </div>

  <!-- Модальное окно пополнения баланса (Ethereum ERC20) -->
  <div id="deposit-modal" class="fixed inset-0 bg-black/80 backdrop-blur-sm hidden items-center justify-center p-4 z-50">
    <div class="cyber-card max-w-sm w-full p-5 border-indigo-500/40">
      <div class="flex items-center gap-3 mb-4">
        <div class="w-10 h-10 rounded-full bg-[#627eea] flex items-center justify-center shrink-0 shadow-lg shadow-indigo-500/30">
          <svg width="20" height="20" viewBox="0 0 256 417" fill="none" xmlns="http://www.w3.org/2000/svg">
            <path d="M127.961 0L125.166 9.5V285.168L127.961 287.958L255.923 212.32L127.961 0Z" fill="#fff" fill-opacity="0.85"/>
            <path d="M127.962 0L0 212.32L127.962 287.959V154.158V0Z" fill="#fff"/>
            <path d="M127.961 312.187L126.386 314.107V412.306L127.961 416.905L255.999 236.587L127.961 312.187Z" fill="#fff" fill-opacity="0.85"/>
            <path d="M127.962 416.905V312.187L0 236.587L127.962 416.905Z" fill="#fff"/>
          </svg>
        </div>
        <div>
          <h3 class="text-base font-bold text-white leading-tight">Ethereum</h3>
          <p class="text-xs text-slate-400">Сеть: ERC20</p>
        </div>
      </div>

      <div class="bg-white p-2.5 rounded-2xl w-44 h-44 mx-auto mb-4 flex items-center justify-center shadow-inner">
        <img src="https://api.qrserver.com/v1/create-qr-code/?size=160x160&data=0x4a0dA8ba0fF877dA1C30BDDB62Df20c14626Ea95" alt="QR-код USDT ERC20" class="w-40 h-40 block" />
      </div>

      <div class="bg-slate-900/90 border border-slate-800 rounded-xl p-3 flex items-center justify-between gap-2.5 mb-4">
        <div class="min-w-0 flex-1">
          <div class="text-[11px] text-slate-400 mb-0.5">Адрес кошелька (USDT ERC20)</div>
          <div class="text-xs font-bold text-white mono break-all">0x4a0dA8ba0fF877dA1C30BDDB62Df20c14626Ea95</div>
        </div>
        <button onclick="copyDepositAddress(this)" class="btn-cyber bg-slate-700 hover:bg-slate-600 text-white text-xs font-semibold px-3 py-2 rounded-lg shrink-0">
          Копировать
        </button>
      </div>

      <div class="bg-slate-900/60 border border-slate-800 rounded-xl p-3 mb-3">
        <label for="deposit-amount" class="block text-[11px] text-slate-400 mb-1.5">Сумма пополнения для теста ($)</label>
        <div class="flex gap-2">
          <input id="deposit-amount" type="number" value="100" min="1" step="any" class="w-full bg-slate-950 border border-slate-700 rounded-lg px-3 py-2 text-sm font-bold text-white mono outline-none focus:border-cyan-400" />
          <button onclick="confirmDeposit()" class="btn-cyber bg-emerald-500 hover:bg-emerald-400 text-slate-950 font-bold px-3.5 py-2 rounded-lg text-xs shrink-0">
            Зачислить
          </button>
        </div>
      </div>

      <button onclick="closeDepositModal()" class="btn-cyber w-full bg-slate-800 hover:bg-slate-700 text-slate-200 font-semibold py-2.5 rounded-xl text-xs">
        Закрыть
      </button>
    </div>
  </div>

  <!-- Модальное окно текстового мануала -->
  <div id="manual-modal" class="fixed inset-0 bg-black/80 backdrop-blur-sm hidden items-center justify-center p-4 z-50">
    <div class="cyber-card max-w-lg w-full p-5 border-cyan-500/40 flex flex-col max-h-[85vh]">
      <div class="flex items-center justify-between border-b border-slate-800 pb-3 mb-3 shrink-0">
        <div>
          <h3 class="text-base font-extrabold text-white mono">📖 МАНУАЛ: ДОХОД НА AI API</h3>
          <p class="text-[11px] text-slate-400">Руководство по перераспределению вычислительных ресурсов</p>
        </div>
        <button onclick="closeManualModal()" class="w-8 h-8 rounded-lg bg-slate-800 hover:bg-slate-700 text-slate-300 font-bold text-sm flex items-center justify-center">
          ✕
        </button>
      </div>

      <div class="log-scroll overflow-y-auto pr-2 space-y-4 text-xs text-slate-300 leading-relaxed">
        <div class="bg-slate-900/70 border border-slate-800 rounded-xl p-3">
          <div class="text-cyan-400 font-bold mb-1">1. Общая база про API</div>
          <p>API — это способ пользоваться нейросетью напрямую, без подписок и приложений. В отличие от подписок, где вы платите за месяц и упираетесь в лимиты, в API оплата идёт строго за фактическое использование: <span class="text-white font-semibold">Запрос → ответ → списание токенов</span>.</p>
        </div>

        <div class="bg-slate-900/70 border border-slate-800 rounded-xl p-3">
          <div class="text-cyan-400 font-bold mb-1">2. Источники ресурса</div>
          <p>То, что продаётся в шопах, чаще всего проксируется через сторонние серверы: <span class="text-white font-semibold">исходный API → сторонний сервер → продажа как готовый объём</span>. Такой доступ дешевле официального, но может иметь плавающую стабильность (7–8/10).</p>
        </div>

        <div class="bg-slate-900/70 border border-slate-800 rounded-xl p-3 space-y-1.5">
          <div class="text-cyan-400 font-bold">3. Поставщики и скупщики</div>
          <p><strong class="text-cyan-300">Шоп (LONG$LAND):</strong> стабильное наличие разных моделей (Opus, GPT, DeepSeek), удобный закуп от 1 ключа.</p>
          <p><strong class="text-amber-300">Селлер (Опт):</strong> продаёт напрямую от 5–10 единиц с хорошей скидкой, но не всегда есть в наличии.</p>
          <p><strong class="text-emerald-300">Скуп №1:</strong> работает с GPT и Opus. Лимит ~25 шт/сутки, обработка 1 час.</p>
          <p><strong class="text-purple-300">Скуп №2:</strong> работает со всеми моделями (Opus, DeepSeek и др.). Лимит ~40 шт/сутки, обработка 2 часа.</p>
        </div>

        <div class="bg-slate-900/70 border border-slate-800 rounded-xl p-3">
          <div class="text-cyan-400 font-bold mb-1">4. Основная связка и спред</div>
          <p>Главный профит делается на модели <span class="text-white font-semibold">Opus (Claude Code) на 1M токенов</span>. Закупка в среднем $9–10.50, цена скупа $12–13+ (в дефицит выше). Спред с 1 ключа — около $2–3. Берёте дешевле → передаёте скупу → ждёте 1–2 часа → получаете выплату.</p>
        </div>

        <div class="bg-slate-900/70 border border-red-500/30 rounded-xl p-3">
          <div class="text-red-400 font-bold mb-1">5. Важные правила и риски</div>
          <p>• <strong class="text-white">Мультиаккинг опасен:</strong> скупы отслеживают транзакции в блокчейне. Попытка обойти лимиты через кучу аккаунтов быстро приводит к перманентному бану.</p>
          <p>• <strong class="text-white">Не светите перекупство:</strong> скуп покупает у вас ради стабильного объёма и скорости, не стоит показывать, что вы просто посредник.</p>
        </div>
      </div>

      <button onclick="closeManualModal()" class="btn-cyber w-full mt-4 bg-cyan-500 hover:bg-cyan-400 text-slate-950 font-bold py-2.5 rounded-xl text-xs shrink-0">
        Понятно, к делу!
      </button>
    </div>
  </div>

  <script>
    // Состояние игры
    let state = {};

    function initGame() {
      state = {
        balance: 0.0,
        netProfit: 0.0,
        goal: 2000.0,
        day: 1,
        hour: 9,
        banRisk: 0,
        reputation: 100,
        multiAccount: false,
        sellerInStock: true,
        inventory: { opus: 0, gpt: 0, ds: 0 },
        avgCost: { opus: 0, gpt: 0, ds: 0 },
        limits: { b1: 0, b2: 0 },
        maxLimits: { b1: 25, b2: 40 },
        prices: {
          shop: { opus: 10.5, gpt: 7.8, ds: 4.5 },
          seller: { opus: 9.0 },
          b1: { opus: 13.0, gpt: 9.8 },
          b2: { opus: 12.6, ds: 6.2 }
        },
        queue: [],
        event: null,
        gameOver: false
      };

      document.getElementById('modal-overlay').classList.add('hidden');
      document.getElementById('modal-overlay').classList.remove('flex');
      document.getElementById('log-feed').innerHTML = '';

      addLog('Система запущена. Баланс: $0.00. Пополните счёт (+), чтобы начать закупку.', 'info');
      rollPrices();
      render();
    }

    function addLog(msg, type = 'info') {
      const feed = document.getElementById('log-feed');
      if (!feed) return;
      const colors = {
        info: 'text-slate-300',
        success: 'text-emerald-400',
        warn: 'text-amber-400',
        error: 'text-red-400'
      };
      const timeStr = `Д${state.day} ${String(state.hour).padStart(2, '0')}:00`;
      const div = document.createElement('div');
      div.className = `${colors[type] || colors.info}`;
      div.textContent = `[${timeStr}] ${msg}`;
      feed.prepend(div);
    }

    function rollPrices() {
      // Небольшие колебания цен
      state.prices.shop.opus = +(9.8 + Math.random() * 1.4).toFixed(2);
      state.prices.shop.gpt = +(7.2 + Math.random() * 1.1).toFixed(2);
      state.prices.shop.ds = +(4.1 + Math.random() * 0.8).toFixed(2);
      state.prices.seller.opus = +(8.5 + Math.random() * 1.0).toFixed(2);

      state.prices.b1.opus = +(12.5 + Math.random() * 1.2).toFixed(2);
      state.prices.b1.gpt = +(9.3 + Math.random() * 0.9).toFixed(2);
      state.prices.b2.opus = +(12.1 + Math.random() * 1.1).toFixed(2);
      state.prices.b2.ds = +(5.8 + Math.random() * 0.8).toFixed(2);

      // Наличие у селлера (80% шанс)
      state.sellerInStock = Math.random() < 0.8;

      // Случайное рыночное событие (30% шанс)
      if (state.day > 1 && Math.random() < 0.35) {
        const events = [
          {
            title: 'Дефицит Opus на рынке!',
            desc: 'Скупщики подняли цену на Opus на +$1.20.',
            apply: () => {
              state.prices.b1.opus = +(state.prices.b1.opus + 1.2).toFixed(2);
              state.prices.b2.opus = +(state.prices.b2.opus + 1.2).toFixed(2);
            }
          },
          {
            title: 'Распродажа в шопе LONG$LAND',
            desc: 'Цены на все модели в шопе снижены на 10%.',
            apply: () => {
              state.prices.shop.opus = +(state.prices.shop.opus * 0.9).toFixed(2);
              state.prices.shop.gpt = +(state.prices.shop.gpt * 0.9).toFixed(2);
              state.prices.shop.ds = +(state.prices.shop.ds * 0.9).toFixed(2);
            }
          },
          {
            title: 'Повышенные лимиты у Скупа №1',
            desc: 'Скуп №1 готов принять до 35 ключей сегодня.',
            apply: () => {
              state.maxLimits.b1 = state.multiAccount ? 70 : 35;
            }
          }
        ];
        const ev = events[Math.floor(Math.random() * events.length)];
        ev.apply();
        state.event = ev;
        addLog(`⚡ Событие: ${ev.title}`, 'warn');
      } else {
        state.event = null;
      }
    }

    function buyKey(source, model, qty) {
      if (state.gameOver) return;
      if (source === 'seller' && !state.sellerInStock) {
        addLog('❌ У селлера сейчас нет ключей в наличии.', 'error');
        return;
      }

      const unitPrice = state.prices[source][model];
      const totalCost = +(unitPrice * qty).toFixed(2);

      if (state.balance < totalCost) {
        addLog(`❌ Недостаточно средств! Нужно $${totalCost.toFixed(2)}.`, 'error');
        return;
      }

      state.balance = +(state.balance - totalCost).toFixed(2);
      const prevQty = state.inventory[model];
      const prevTotal = prevQty * state.avgCost[model];
      state.inventory[model] += qty;
      state.avgCost[model] = (prevTotal + totalCost) / state.inventory[model];

      const sourceName = source === 'shop' ? 'Шоп' : 'Селлер';
      addLog(`🛒 Куплено ${qty}x ${model.toUpperCase()} (${sourceName}) за $${totalCost.toFixed(2)}.`, 'info');
      render();
    }

    function sellToBuyer(buyerId, model, qty) {
      if (state.gameOver) return;
      const available = state.inventory[model];
      if (available <= 0) {
        addLog(`❌ Нет ключей ${model.toUpperCase()} в инвентаре.`, 'error');
        return;
      }

      const bKey = buyerId === 1 ? 'b1' : 'b2';
      const remainingLimit = state.maxLimits[bKey] - state.limits[bKey];
      if (remainingLimit <= 0) {
        addLog(`❌ Дневной лимит Скупа №${buyerId} исчерпан.`, 'error');
        return;
      }

      const actualQty = Math.min(qty, available, remainingLimit);
      const sellPrice = state.prices[bKey][model];
      const revenue = +(sellPrice * actualQty).toFixed(2);
      const costBasis = +(state.avgCost[model] * actualQty).toFixed(2);
      const profit = +(revenue - costBasis).toFixed(2);

      state.inventory[model] -= actualQty;
      state.limits[bKey] += actualQty;

      const hours = buyerId === 1 ? 1 : 2;
      state.queue.push({
        buyerId,
        model,
        qty: actualQty,
        revenue,
        profit,
        hoursLeft: hours
      });

      if (state.multiAccount) {
        const riskGain = Math.ceil(actualQty * 1.8);
        state.banRisk = Math.min(100, state.banRisk + riskGain);
        if (state.banRisk >= 100) {
          triggerGameOver(false, 'Блокчейн-аналитика выявила мультиаккинг! Ваши аккаунты заблокированы скупами.');
          return;
        }
      }

      addLog(`📤 Отправлено ${actualQty}x ${model.toUpperCase()} Скупу №${buyerId} (ожидание ${hours} ч).`, 'info');
      render();
    }

    function sellAllToBuyer(buyerId, model) {
      const available = state.inventory[model];
      if (available > 0) {
        sellToBuyer(buyerId, model, available);
      } else {
        addLog(`❌ Нет ключей ${model.toUpperCase()} для продажи.`, 'error');
      }
    }

    function toggleMultiAccount() {
      if (state.gameOver) return;
      state.multiAccount = !state.multiAccount;
      state.maxLimits.b1 = state.multiAccount ? 50 : 25;
      state.maxLimits.b2 = state.multiAccount ? 80 : 40;
      addLog(
        state.multiAccount
          ? '⚠️ Мультиаккинг ВКЛ: лимиты удвоены, но растёт риск бана!'
          : '🛡️ Мультиаккинг ВЫКЛ: работа с одного чистого аккаунта.',
        state.multiAccount ? 'warn' : 'info'
      );
      render();
    }

    function advanceTime(hours) {
      if (state.gameOver) return;
      state.hour += hours;

      // Обработка очереди
      for (let i = state.queue.length - 1; i >= 0; i--) {
        const order = state.queue[i];
        order.hoursLeft -= hours;
        if (order.hoursLeft <= 0) {
          state.balance = +(state.balance + order.revenue).toFixed(2);
          state.netProfit = +(state.netProfit + order.profit).toFixed(2);
          addLog(`💰 Выплата от Скупа №${order.buyerId}: +$${order.revenue.toFixed(2)} (чистыми +$${order.profit.toFixed(2)}).`, 'success');
          state.queue.splice(i, 1);
        }
      }

      if (state.hour >= 24) {
        state.hour -= 24;
        state.day += 1;
        state.limits = { b1: 0, b2: 0 };
        state.maxLimits = {
          b1: state.multiAccount ? 50 : 25,
          b2: state.multiAccount ? 80 : 40
        };
        if (!state.multiAccount && state.banRisk > 0) {
          state.banRisk = Math.max(0, state.banRisk - 10);
        }
        rollPrices();
        addLog(`🌅 Наступил День ${state.day}. Лимиты скупщиков обновлены.`, 'info');
      }

      if (state.netProfit >= state.goal) {
        triggerGameOver(true, `Вы заработали $${state.netProfit.toFixed(2)} чистой прибыли на арбитраже AI API за ${state.day} дн.!`);
        return;
      }

      render();
    }

    function nextDay() {
      if (state.gameOver) return;
      const hoursToNextMorning = (24 - state.hour) + 9;
      advanceTime(hoursToNextMorning);
    }

    function triggerGameOver(isWin, desc) {
      state.gameOver = true;
      const overlay = document.getElementById('modal-overlay');
      document.getElementById('modal-icon').textContent = isWin ? '🏆' : '🚫';
      document.getElementById('modal-title').textContent = isWin ? 'Цель достигнута!' : 'Перманентный бан!';
      document.getElementById('modal-desc').textContent = desc;
      overlay.classList.remove('hidden');
      overlay.classList.add('flex');
      render();
    }

    function render() {
      document.getElementById('hud-time').textContent = `День ${state.day} • ${String(state.hour).padStart(2, '0')}:00`;
      document.getElementById('hud-balance').textContent = `$${state.balance.toFixed(2)}`;
      document.getElementById('hud-profit').textContent = `$${state.netProfit.toFixed(2)}`;

      const goalPct = Math.min(100, Math.max(0, (state.netProfit / state.goal) * 100));
      document.getElementById('hud-goal-pct').textContent = `${goalPct.toFixed(0)}%`;
      document.getElementById('hud-goal-bar').style.width = `${goalPct}%`;

      document.getElementById('hud-ban-text').textContent = `${state.banRisk}%`;
      const banBar = document.getElementById('hud-ban-bar');
      banBar.style.width = `${state.banRisk}%`;
      banBar.className = `h-full transition-all duration-300 ${
        state.banRisk > 65 ? 'bg-red-500' : state.banRisk > 30 ? 'bg-amber-500' : 'bg-emerald-500'
      }`;

      // Инвентарь
      document.getElementById('inv-opus').textContent = state.inventory.opus;
      document.getElementById('inv-gpt').textContent = state.inventory.gpt;
      document.getElementById('inv-ds').textContent = state.inventory.ds;

      // Цены
      document.getElementById('price-shop-opus').textContent = `$${state.prices.shop.opus.toFixed(2)} / шт`;
      document.getElementById('price-shop-gpt').textContent = `$${state.prices.shop.gpt.toFixed(2)} / шт`;
      document.getElementById('price-shop-ds').textContent = `$${state.prices.shop.ds.toFixed(2)} / шт`;
      document.getElementById('price-seller-opus').textContent = `$${state.prices.seller.opus.toFixed(2)} / шт`;

      document.getElementById('buy-b1-opus').textContent = `Платит: $${state.prices.b1.opus.toFixed(2)}`;
      document.getElementById('buy-b1-gpt').textContent = `Платит: $${state.prices.b1.gpt.toFixed(2)}`;
      document.getElementById('buy-b2-opus').textContent = `Платит: $${state.prices.b2.opus.toFixed(2)}`;
      document.getElementById('buy-b2-ds').textContent = `Платит: $${state.prices.b2.ds.toFixed(2)}`;

      // Статус селлера
      const sellerStatus = document.getElementById('seller-status');
      sellerStatus.textContent = state.sellerInStock ? 'В наличии' : 'Нет в наличии';
      sellerStatus.className = state.sellerInStock
        ? 'text-[10px] bg-emerald-500/15 text-emerald-400 px-2 py-0.5 rounded-full font-semibold'
        : 'text-[10px] bg-red-500/15 text-red-400 px-2 py-0.5 rounded-full font-semibold';
      document.getElementById('btn-seller-5').disabled = !state.sellerInStock;
      document.getElementById('btn-seller-10').disabled = !state.sellerInStock;

      // Лимиты
      document.getElementById('limit-b1').textContent = `${state.limits.b1}/${state.maxLimits.b1}`;
      document.getElementById('limit-b2').textContent = `${state.limits.b2}/${state.maxLimits.b2}`;

      // Кнопка мультиаккаунта
      const btnMulti = document.getElementById('btn-multi');
      btnMulti.textContent = state.multiAccount ? 'Мультиакк: ВКЛ' : 'Мультиакк: ВЫКЛ';
      btnMulti.className = state.multiAccount
        ? 'btn-cyber text-[11px] font-bold px-2.5 py-1 rounded-lg border border-amber-500/50 bg-amber-500/20 text-amber-300'
        : 'btn-cyber text-[11px] font-bold px-2.5 py-1 rounded-lg border border-slate-700 bg-slate-800 text-slate-300';

      // Баннер события
      const evBanner = document.getElementById('event-banner');
      if (state.event) {
        evBanner.classList.remove('hidden');
        document.getElementById('event-title').textContent = state.event.title;
        document.getElementById('event-desc').textContent = state.event.desc;
      } else {
        evBanner.classList.add('hidden');
      }

      // Очередь обработки
      document.getElementById('queue-count').textContent = `${state.queue.length} активных`;
      const queueList = document.getElementById('queue-list');
      if (state.queue.length === 0) {
        queueList.innerHTML = 'Нет активных заявок. Купите ключи и отправьте их скупщику.';
      } else {
        queueList.innerHTML = state.queue.map(o => `
          <div class="flex items-center justify-between bg-slate-900/80 border border-slate-800 rounded-lg px-3 py-2">
            <div>
              <span class="font-bold text-white">${o.qty}x ${o.model.toUpperCase()}</span>
              <span class="text-slate-400"> → Скуп №${o.buyerId}</span>
            </div>
            <div class="mono text-right">
              <span class="text-emerald-400 font-bold">+$${o.revenue.toFixed(2)}</span>
              <span class="text-cyan-400 ml-2">(${o.hoursLeft} ч)</span>
            </div>
          </div>
        `).join('');
      }
    }

    function resetGame() {
      initGame();
    }

    function openDepositModal() {
      const modal = document.getElementById('deposit-modal');
      modal.classList.remove('hidden');
      modal.classList.add('flex');
    }

    function closeDepositModal() {
      const modal = document.getElementById('deposit-modal');
      modal.classList.add('hidden');
      modal.classList.remove('flex');
    }

    function copyDepositAddress(btn) {
      const address = '0x4a0dA8ba0fF877dA1C30BDDB62Df20c14626Ea95';
      const tempInput = document.createElement('input');
      tempInput.value = address;
      document.body.appendChild(tempInput);
      tempInput.select();
      try {
        document.execCommand('copy');
        const orig = btn.textContent;
        btn.textContent = 'Скопировано';
        btn.classList.remove('bg-slate-700', 'hover:bg-slate-600');
        btn.classList.add('bg-emerald-600');
        setTimeout(() => {
          btn.textContent = orig;
          btn.classList.remove('bg-emerald-600');
          btn.classList.add('bg-slate-700', 'hover:bg-slate-600');
        }, 1500);
      } catch (e) {
        addLog('❌ Не удалось скопировать адрес.', 'error');
      }
      document.body.removeChild(tempInput);
    }

    function confirmDeposit() {
      const input = document.getElementById('deposit-amount');
      const amount = parseFloat(input.value);
      if (!amount || amount <= 0) {
        addLog('❌ Введите корректную сумму пополнения.', 'error');
        return;
      }
      state.balance = +(state.balance + amount).toFixed(2);
      addLog(`💳 Баланс пополнен на $${amount.toFixed(2)} (USDT ERC20).`, 'success');
      closeDepositModal();
      render();
    }

    function openManualModal() {
      const modal = document.getElementById('manual-modal');
      modal.classList.remove('hidden');
      modal.classList.add('flex');
    }

    function closeManualModal() {
      const modal = document.getElementById('manual-modal');
      modal.classList.add('hidden');
      modal.classList.remove('flex');
    }

    window.onload = initGame;
  </script>
</body>
</html>
