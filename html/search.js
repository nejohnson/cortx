// CoRTX Documentation Search
const searchIndex = [
    // Getting Started
    { title: 'Introduction', url: 'getting-started/index.html',
      keywords: 'introduction overview start cooperative multitasking', section: 'Getting Started' },
    { title: 'Installation', url: 'getting-started/installation.html',
      keywords: 'install build make gcc compiler toolchain', section: 'Getting Started' },
    { title: 'First Program', url: 'getting-started/first-program.html',
      keywords: 'hello world example tutorial task button', section: 'Getting Started' },
    { title: 'Architecture', url: 'getting-started/architecture.html',
      keywords: 'architecture design queue event dispatch loop', section: 'Getting Started' },

    // User Guide
    { title: 'Tasks', url: 'guide/tasks.html',
      keywords: 'task handler register xmacro CTX_USERTASK init', section: 'User Guide' },
    { title: 'Events', url: 'guide/events.html',
      keywords: 'event post cancel queue ctxPostEvent ctxCancelEvent', section: 'User Guide' },
    { title: 'Timing', url: 'guide/timing.html',
      keywords: 'time delay wait delta immediate CTX_EV_IMMEDIATE', section: 'User Guide' },
    { title: 'Porting', url: 'guide/porting.html',
      keywords: 'port platform _ctxSysDelay _ctxSysAbort embedded', section: 'User Guide' },

    // API Reference
    { title: 'API Overview', url: 'api/index.html',
      keywords: 'api reference functions', section: 'API Reference' },
    { title: 'Kernel API', url: 'api/kernel.html',
      keywords: 'kernel ctxInit ctxRun initialize start', section: 'API Reference' },
    { title: 'Event API', url: 'api/events.html',
      keywords: 'ctxPostEvent ctxCancelEvent post cancel event', section: 'API Reference' },
    { title: 'Types & Macros', url: 'api/types.html',
      keywords: 'types CTX_TaskId CTX_EventId CTX_EvTime CTX_Event_T macro', section: 'API Reference' },

    // Examples
    { title: 'Examples Overview', url: 'examples/index.html',
      keywords: 'examples tutorials', section: 'Examples' },
    { title: 'Blinky', url: 'examples/blinky.html',
      keywords: 'blink led periodic timer example', section: 'Examples' },
    { title: 'State Machine', url: 'examples/state-machine.html',
      keywords: 'state machine switch case event driven', section: 'Examples' }
];

function initSearch() {
    const searchInput = document.getElementById('search-input');
    const searchResults = document.getElementById('search-results');
    
    if (!searchInput || !searchResults) return;
    
    searchInput.addEventListener('input', function() {
        const query = this.value.toLowerCase().trim();
        
        if (query.length < 2) {
            searchResults.innerHTML = '';
            searchResults.style.display = 'none';
            return;
        }
        
        const results = searchIndex.filter(item => {
            return item.title.toLowerCase().includes(query) ||
                   item.keywords.toLowerCase().includes(query) ||
                   item.section.toLowerCase().includes(query);
        });
        
        if (results.length === 0) {
            searchResults.innerHTML = '<div class="search-no-results">No results found</div>';
        } else {
            searchResults.innerHTML = results.map(item => `
                <a href="${getBasePath()}${item.url}" class="search-result">
                    <span class="search-result-title">${item.title}</span>
                    <span class="search-result-section">${item.section}</span>
                </a>
            `).join('');
        }
        searchResults.style.display = 'block';
    });
    
    // Close results when clicking outside
    document.addEventListener('click', function(e) {
        if (!searchInput.contains(e.target) && !searchResults.contains(e.target)) {
            searchResults.style.display = 'none';
        }
    });
}

function getBasePath() {
    // Determine depth by checking if we're in a subdirectory
    // Look at the current page's script src to determine relative path
    const scripts = document.getElementsByTagName('script');
    for (let i = 0; i < scripts.length; i++) {
        const src = scripts[i].src;
        if (src.includes('search.js')) {
            if (src.includes('../search.js')) {
                return '../';
            }
            return '';
        }
    }
    // Fallback: check if style.css link uses ../
    const links = document.getElementsByTagName('link');
    for (let i = 0; i < links.length; i++) {
        const href = links[i].href;
        if (href.includes('style.css')) {
            if (href.includes('../style.css')) {
                return '../';
            }
            return '';
        }
    }
    return '';
}

document.addEventListener('DOMContentLoaded', initSearch);
