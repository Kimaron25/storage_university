/**
 * Main module - initialization and coordination
 */


const eventStats = {
    clicks: 0,
    keys: 0,
    drags: 0,
    drops: 0,
    followModeActivations: 0
};


window.mouseX = 0;
window.mouseY = 0;

(function init() {
    
    logEvent('Система инициализирована. Кликни или нажми любую клавишу для теста.', 'info');
    
    
    document.addEventListener('mousemove', function(e) {
        window.mouseX = e.clientX;
        window.mouseY = e.clientY;
        
        
        const coordinates = document.querySelector('.coordinates');
        if (coordinates) {
            coordinates.textContent = `Мышь: (${e.clientX}, ${e.clientY})`;
            coordinates.innerHTML = `Мышь: <span style="color:#4CAF50">${e.clientX}</span>, <span style="color:#2196F3">${e.clientY}</span>`;
        }
    });
    
    
    if (!document.querySelector('.coordinates')) {
        const coordinates = document.createElement('div');
        coordinates.className = 'coordinates';
        coordinates.textContent = 'Мышь: (0, 0)';
        document.body.appendChild(coordinates);
    }
    
    
    function updateStats() {
        document.getElementById('click-count').textContent = eventStats.clicks;
        document.getElementById('key-count').textContent = eventStats.keys;
        document.getElementById('drag-count').textContent = eventStats.drags;
        document.getElementById('drop-count').textContent = eventStats.drops;
        
        
        const followCountElement = document.getElementById('follow-count');
        if (followCountElement) {
            followCountElement.textContent = eventStats.followModeActivations;
        }
    }
    
    
    document.body.addEventListener('user-click', function() {
        eventStats.clicks++;
        updateStats();
    });
    
    document.body.addEventListener('key-pressed', function() {
        eventStats.keys++;
        updateStats();
    });
    
    document.body.addEventListener('drag-start', function() {
        eventStats.drags++;
        updateStats();
    });
    
    document.body.addEventListener('drag-end', function(e) {
        if (e.detail.droppedInZone) {
            eventStats.drops++;
            updateStats();
        }
    });
    
    document.body.addEventListener('follow-mode-changed', function(e) {
        if (e.detail.enabled) {
            eventStats.followModeActivations++;
            
            
            if (!document.getElementById('follow-count')) {
                const statsGrid = document.querySelector('.stats-grid');
                if (statsGrid) {
                    const followStat = document.createElement('div');
                    followStat.className = 'stat-item';
                    followStat.innerHTML = `Режим следования: <span class="stat-value" id="follow-count">0</span>`;
                    statsGrid.appendChild(followStat);
                }
            }
        }
        updateStats();
    });
    
    
    document.getElementById('reset-position').addEventListener('click', function() {
        const draggable = document.getElementById('draggable-element');
        draggable.style.left = '100px';
        draggable.style.top = '200px';
        
        const dropzone = document.getElementById('dropzone');
        dropzone.classList.remove('dropped');
        
        logEvent('Позиция кубика сброшена', 'info');
    });
    
    
    const followButton = document.createElement('button');
    followButton.textContent = 'Вкл/Выкл режим следования';
    followButton.style.backgroundColor = '#FF9800';
    
    
    const resetButton = document.getElementById('reset-position');
    resetButton.parentNode.insertBefore(followButton, resetButton);
    
    followButton.addEventListener('click', function() {
        if (window.toggleFollowMode) {
            window.toggleFollowMode();
        } else {
            logEvent('Функция toggleFollowMode не найдена', 'info');
        }
    });
    
    
    document.addEventListener('keydown', function(e) {
        if (e.key === 'Escape' && window.toggleFollowMode) {
            
            const draggable = document.getElementById('draggable-element');
            if (draggable && draggable.classList.contains('follow-mode')) {
                window.toggleFollowMode();
                logEvent('Режим следования выключен по нажатию ESC', 'follow');
            }
        }
        
        
        if (e.key.toLowerCase() === 'f' && window.toggleFollowMode) {
            window.toggleFollowMode();
        }
    });
    
    
    updateStats();
    
    
    const instructions = document.querySelector('.instructions');
    if (instructions) {
        const hotkeysInfo = document.createElement('p');
        hotkeysInfo.innerHTML = '<strong>Горячие клавиши:</strong> F - режим следования, ESC - выход из режима';
        instructions.appendChild(hotkeysInfo);
    }
    
    logEvent('Готово! Нажми F для включения режима следования', 'info');
    console.log('Custom Events Module initialized successfully');
})();


if (typeof logEvent === 'undefined') {
    console.error('logEvent function not found. Make sure events.js is loaded before main.js');
    
    window.logEvent = function(message, type) {
        console.log(`[${type.toUpperCase()}] ${message}`);
    };
}

if (typeof createClickEvent === 'undefined') {
    console.error('createClickEvent function not found.');
    window.createClickEvent = function(x, y) {
        return new CustomEvent('user-click', {
            detail: { x, y, timestamp: Date.now() }
        });
    };
}