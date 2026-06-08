function createCookie() {
    
    const date = new Date();
    date.setTime(date.getTime() + (3600 * 1000));
    
    
    document.cookie = `user=student; expires=${date.toUTCString()}; path=/`;
    
    
    document.cookie = `user=student; max-age=3600; path=/`;
    
    
    if (window.location.protocol === 'file:') {
        localStorage.setItem('user_cookie', 'student');
        localStorage.setItem('user_cookie_expiry', date.getTime().toString());
        console.log("⚠️  File protocol: cookie сохранено в localStorage");
    }
    
    console.log("Cookie создано: user=student на 1 час");
    setTimeout(checkCookie, 100);
}

function checkCookie() {
    let userCookie = null;
    
    
    const cookies = document.cookie.split(';');
    for (let i = 0; i < cookies.length; i++) {
        const cookie = cookies[i].trim();
        if (cookie.startsWith("user=")) {
            userCookie = cookie.substring(5);
            break;
        }
    }
    
    
    if (!userCookie && window.location.protocol === 'file:') {
        const expiry = localStorage.getItem('user_cookie_expiry');
        if (expiry && Date.now() < parseInt(expiry)) {
            userCookie = localStorage.getItem('user_cookie');
            console.log("⚠️  File protocol: cookie найдено в localStorage");
        } else {
            
            localStorage.removeItem('user_cookie');
            localStorage.removeItem('user_cookie_expiry');
        }
    }
    
    if (userCookie) {
        console.log("✅ Найдено cookie: user=" + userCookie);
    } else {
        console.log("❌ Cookie 'user' не найдено");
        console.log("Все cookies:", document.cookie);
        console.log("Протокол:", window.location.protocol);
    }
    
    return userCookie;
}

function deleteCookie() {
    
    document.cookie = "user=; expires=Thu, 01 Jan 1970 00:00:00 UTC; path=/;";
    document.cookie = "user=; max-age=0; path=/";
    
    
    localStorage.removeItem('user_cookie');
    localStorage.removeItem('user_cookie_expiry');
    
    console.log("Cookie удалено");
    setTimeout(checkCookie, 100);
}


document.addEventListener('DOMContentLoaded', function() {
    console.log("Проверка cookie при загрузке:");
    console.log("Протокол:", window.location.protocol);
    checkCookie();
});