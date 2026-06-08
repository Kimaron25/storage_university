

document.addEventListener('DOMContentLoaded', function() {
    
    const themeToggleContainer = document.createElement('div');
    themeToggleContainer.className = 'theme-toggle-container';
    
    const themeToggleButton = document.createElement('button');
    themeToggleButton.id = 'themeToggle';
    themeToggleButton.textContent = '🌙 Тёмная тема';
    
    themeToggleContainer.appendChild(themeToggleButton);
    document.body.appendChild(themeToggleContainer);

    
    const savedTheme = localStorage.getItem('theme');
    
    if (savedTheme === 'dark') {
        document.body.classList.add('dark');
        themeToggleButton.textContent = '☀️ Светлая тема';
    }

    
    themeToggleButton.addEventListener('click', function() {
        document.body.classList.toggle('dark');
        
        const isDarkTheme = document.body.classList.contains('dark');
        const currentTheme = isDarkTheme ? 'dark' : 'light';
        
        
        localStorage.setItem('theme', currentTheme);
        
        
        themeToggleButton.textContent = isDarkTheme ? '☀️ Светлая тема' : '🌙 Тёмная тема';
    });
});