    function createClickEvent(clientX, clientY) {
    return new CustomEvent('user-click', {
        detail: {
            x: clientX,
            y: clientY,
            timestamp: Date.now()
        },
        bubbles: true,
        cancelable: true
    });
}


document.addEventListener('click', function(e) {
    const customEvent = createClickEvent(e.clientX, e.clientY);
    document.body.dispatchEvent(customEvent);
    
    
    logEvent(`Click registered: x=${e.clientX}, y=${e.clientY}`, 'click');
});


document.body.addEventListener('user-click', function(e) {
    console.log('Click registered:', e.detail);
});


document.addEventListener('keydown', function(e) {
    const keyEvent = new CustomEvent('key-pressed', {
        detail: {
            key: e.key,
            code: e.code,
            ctrlKey: e.ctrlKey,
            altKey: e.altKey,
            shiftKey: e.shiftKey,
            metaKey: e.metaKey,
            timestamp: Date.now()
        },
        bubbles: true,
        cancelable: true
    });
    
    document.body.dispatchEvent(keyEvent);
    
    
    logEvent(`Key pressed: ${e.key} (code: ${e.code})`, 'key');
});


document.body.addEventListener('key-pressed', function(e) {
    console.log('Key pressed:', e.detail);
});


function logEvent(message, type) {
    const log = document.getElementById('event-log');
    if (!log) return;
    
    const entry = document.createElement('div');
    entry.className = `log-entry ${type}`;
    const time = new Date().toLocaleTimeString([], { hour12: false });
    entry.textContent = `[${time}.${Date.now() % 1000}] ${message}`;
    log.appendChild(entry);
    log.scrollTop = log.scrollHeight;
}


if (typeof module !== 'undefined' && module.exports) {
    module.exports = {
        createClickEvent,
        logEvent
    };
}