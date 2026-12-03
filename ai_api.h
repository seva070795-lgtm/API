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
      <div class="text-right mono">
        <div id="hud-time" class="text-xs sm:text-sm font-bold text-cyan-300">День 1 • 09:00</div>
        <div id="hud-rep" class="text-[11px] text-emerald-400">Репутация: 100%</div>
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
// ... existing code ... -->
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

    window.onload = initGame;
  </script>
</body>
</html>
