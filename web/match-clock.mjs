// Keep the guest's requested Sleep duration when the game tab is hidden.
// The worker only schedules wakeups. In multiplayer each frame still requires every
// player's input on the main thread.
self.onmessage=({data:{id,ms}})=>setTimeout(()=>self.postMessage(id),ms)
