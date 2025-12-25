/**
 * Drag'n'Drop module with custom events and follow mode
 */

(function initDragAndDrop() {
    const draggable = document.getElementById('draggable-element');
    const dropzone = document.getElementById('dropzone');
    
    if (!draggable || !dropzone) {
        console.warn('Drag and Drop elements not found in DOM');
        return;
    }
    
    let isDragging = false;
    let isFollowMode = false;
    let offsetX, offsetY;
    let originalPosition = { x: 100, y: 200 };
    let followInterval;
    let trailInterval;
    let trails = [];

    
    draggable.innerHTML = 'Кликни и тащи меня!<br><small>Или включи режим следования</small>';

    
    function createDragEvent(type, detail) {
        return new CustomEvent(`drag-${type}`, {
            detail: detail,
            bubbles: true,
            cancelable: true
        });
    }

    
    function toggleFollowMode() {
        isFollowMode = !isFollowMode;
        
        if (isFollowMode) {
            draggable.classList.add('follow-mode');
            draggable.innerHTML = 'Следую за тобой!<br><small>Нажми ESC для выхода</small>';
            logEvent('Включен режим следования за курсором', 'follow');
            
            
            followInterval = setInterval(followCursor, 16); 
            
            
            trailInterval = setInterval(createTrail, 50);
            
            
            const followEvent = new CustomEvent('follow-mode-changed', {
                detail: { enabled: true, timestamp: Date.now() },
                bubbles: true
            });
            document.body.dispatchEvent(followEvent);
            
        } else {
            draggable.classList.remove('follow-mode');
            draggable.innerHTML = 'Кликни и тащи меня!<br><small>Или включи режим следования</small>';
            logEvent('Режим следования выключен', 'follow');
            
            clearInterval(followInterval);
            clearInterval(trailInterval);
            
            
            setTimeout(clearTrails, 2000);
            
            
            const followEvent = new CustomEvent('follow-mode-changed', {
                detail: { enabled: false, timestamp: Date.now() },
                bubbles: true
            });
            document.body.dispatchEvent(followEvent);
        }
        
        updateModeIndicator();
    }

    
    function followCursor() {
        if (!isFollowMode) return;
        
        const mouseX = window.mouseX || 0;
        const mouseY = window.mouseY || 0;
        
        if (mouseX === 0 && mouseY === 0) return;
        
        
        const currentX = parseInt(draggable.style.left) || originalPosition.x;
        const currentY = parseInt(draggable.style.top) || originalPosition.y;
        
        const targetX = mouseX - draggable.offsetWidth / 2;
        const targetY = mouseY - draggable.offsetHeight / 2;
        
        
        const newX = currentX + (targetX - currentX) * 0.2;
        const newY = currentY + (targetY - currentY) * 0.2;
        
        
        const maxX = window.innerWidth - draggable.offsetWidth;
        const maxY = window.innerHeight - draggable.offsetHeight;
        
        const finalX = Math.max(0, Math.min(newX, maxX));
        const finalY = Math.max(0, Math.min(newY, maxY));
        
        draggable.style.left = finalX + 'px';
        draggable.style.top = finalY + 'px';
        
        
        checkDropzoneOverlap();
    }

    
    function createTrail() {
        if (!isFollowMode || trails.length > 20) return;
        
        const trail = document.createElement('div');
        trail.className = 'trail';
        
        const x = parseInt(draggable.style.left) + draggable.offsetWidth / 2;
        const y = parseInt(draggable.style.top) + draggable.offsetHeight / 2;
        
        trail.style.left = (x - 5) + 'px';
        trail.style.top = (y - 5) + 'px';
        trail.style.backgroundColor = `rgba(255, 152, 0, ${0.7 - trails.length * 0.03})`;
        
        document.body.appendChild(trail);
        trails.push(trail);
        
        
        setTimeout(() => {
            if (trail.parentNode) {
                trail.style.opacity = '0';
                trail.style.transform = 'scale(0.5)';
                setTimeout(() => {
                    if (trail.parentNode) {
                        trail.parentNode.removeChild(trail);
                        trails = trails.filter(t => t !== trail);
                    }
                }, 300);
            }
        }, 1000);
    }

    
    function clearTrails() {
        trails.forEach(trail => {
            if (trail.parentNode) {
                trail.parentNode.removeChild(trail);
            }
        });
        trails = [];
    }

    
    function checkDropzoneOverlap() {
        const draggableRect = draggable.getBoundingClientRect();
        const dropzoneRect = dropzone.getBoundingClientRect();
        
        const isOverDropzone = 
            draggableRect.left < dropzoneRect.right &&
            draggableRect.right > dropzoneRect.left &&
            draggableRect.top < dropzoneRect.bottom &&
            draggableRect.bottom > dropzoneRect.top;
        
        dropzone.classList.toggle('active', isOverDropzone);
    }

    
    draggable.addEventListener('mousedown', startDrag);
    draggable.addEventListener('touchstart', startDragTouch, { passive: false });

    function startDrag(e) {
        if (isFollowMode) return; 
        
        e.preventDefault();
        e.stopPropagation();
        
        isDragging = true;
        draggable.classList.add('dragging');
        draggable.innerHTML = 'Тащусь!';
        
        const clientX = e.clientX || e.touches[0].clientX;
        const clientY = e.clientY || e.touches[0].clientY;
        
        const rect = draggable.getBoundingClientRect();
        offsetX = clientX - rect.left;
        offsetY = clientY - rect.top;
        
        document.addEventListener('mousemove', drag);
        document.addEventListener('mouseup', stopDrag);
        document.addEventListener('touchmove', dragTouch, { passive: false });
        document.addEventListener('touchend', stopDragTouch);
        
        
        const dragStartEvent = createDragEvent('start', {
            element: draggable.id,
            position: { x: rect.left, y: rect.top },
            timestamp: Date.now()
        });
        document.body.dispatchEvent(dragStartEvent);
        
        logEvent('Начало перетаскивания', 'drag');
    }

    function startDragTouch(e) {
        if (isFollowMode) return;
        startDrag(e);
    }

    function drag(e) {
        if (!isDragging) return;
        
        e.preventDefault();
        
        const clientX = e.clientX;
        const clientY = e.clientY;
        
        
        const maxX = window.innerWidth - draggable.offsetWidth;
        const maxY = window.innerHeight - draggable.offsetHeight;
        
        let newX = clientX - offsetX;
        let newY = clientY - offsetY;
        
        
        newX = Math.max(0, Math.min(newX, maxX));
        newY = Math.max(0, Math.min(newY, maxY));
        
        draggable.style.left = newX + 'px';
        draggable.style.top = newY + 'px';
        
        
        checkDropzoneOverlap();
        
        
        const dragMoveEvent = createDragEvent('move', {
            element: draggable.id,
            position: { x: newX, y: newY },
            timestamp: Date.now()
        });
        document.body.dispatchEvent(dragMoveEvent);
    }

    function dragTouch(e) {
        if (!isDragging) return;
        
        e.preventDefault();
        
        const clientX = e.touches[0].clientX;
        const clientY = e.touches[0].clientY;
        
        
        const maxX = window.innerWidth - draggable.offsetWidth;
        const maxY = window.innerHeight - draggable.offsetHeight;
        
        let newX = clientX - offsetX;
        let newY = clientY - offsetY;
        
        
        newX = Math.max(0, Math.min(newX, maxX));
        newY = Math.max(0, Math.min(newY, maxY));
        
        draggable.style.left = newX + 'px';
        draggable.style.top = newY + 'px';
        
        
        checkDropzoneOverlap();
    }

    function stopDrag() {
        if (!isDragging) return;
        
        isDragging = false;
        draggable.classList.remove('dragging');
        draggable.innerHTML = 'Кликни и тащи меня!<br><small>Или включи режим следования</small>';
        
        document.removeEventListener('mousemove', drag);
        document.removeEventListener('mouseup', stopDrag);
        
        
        const draggableRect = draggable.getBoundingClientRect();
        const dropzoneRect = dropzone.getBoundingClientRect();
        
        const wasDroppedInZone = 
            draggableRect.left < dropzoneRect.right &&
            draggableRect.right > dropzoneRect.left &&
            draggableRect.top < dropzoneRect.bottom &&
            draggableRect.bottom > dropzoneRect.top;
        
        if (wasDroppedInZone) {
            
            const centerX = dropzoneRect.left + dropzoneRect.width/2 - draggableRect.width/2;
            const centerY = dropzoneRect.top + dropzoneRect.height/2 - draggableRect.height/2;
            
            draggable.style.left = centerX + 'px';
            draggable.style.top = centerY + 'px';
            
            dropzone.classList.add('dropped');
            
            logEvent('Элемент успешно помещен в Drop Zone!', 'drag');
        } else {
            dropzone.classList.remove('dropped');
        }
        
        dropzone.classList.remove('active');
        
        
        const dragEndEvent = createDragEvent('end', {
            element: draggable.id,
            position: { 
                x: parseInt(draggable.style.left) || originalPosition.x, 
                y: parseInt(draggable.style.top) || originalPosition.y 
            },
            droppedInZone: wasDroppedInZone,
            timestamp: Date.now()
        });
        document.body.dispatchEvent(dragEndEvent);
    }

    function stopDragTouch() {
        stopDrag();
        document.removeEventListener('touchmove', dragTouch);
        document.removeEventListener('touchend', stopDragTouch);
    }

    
    function updateModeIndicator() {
        const indicator = document.getElementById('mode-indicator');
        if (indicator) {
            const dot = indicator.querySelector('.mode-dot');
            const text = indicator.querySelector('.mode-text');
            
            if (isFollowMode) {
                dot.className = 'mode-dot follow';
                text.textContent = 'Режим следования: ВКЛ';
            } else {
                dot.className = 'mode-dot';
                text.textContent = 'Режим следования: ВЫКЛ';
            }
        }
    }

    
    function createModeIndicator() {
        const indicator = document.createElement('div');
        indicator.id = 'mode-indicator';
        indicator.className = 'mode-indicator';
        indicator.innerHTML = `
            <div class="mode-dot"></div>
            <span class="mode-text">Режим следования: ВЫКЛ</span>
        `;
        document.body.appendChild(indicator);
        updateModeIndicator();
    }

    
    createModeIndicator();

    
    document.body.addEventListener('drag-start', function(e) {
        console.log('Drag started:', e.detail);
    });
    
    document.body.addEventListener('drag-move', function(e) {
        console.log('Dragging:', e.detail);
    });
    
    document.body.addEventListener('drag-end', function(e) {
        console.log('Drag ended:', e.detail);
    });
    
    document.body.addEventListener('follow-mode-changed', function(e) {
        console.log('Follow mode changed:', e.detail);
    });

    
    window.toggleFollowMode = toggleFollowMode;

    if (typeof module !== 'undefined' && module.exports) {
        module.exports = {
            createDragEvent,
            initDragAndDrop,
            toggleFollowMode
        };
    }
})();