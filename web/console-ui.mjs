// Share the metal frame and instruments with Options, without copying controls.
export function consoleUI(heading,language,kind) {
  const element=tag=>document.createElement(tag)
  const dialog=element('dialog'),screen=element('div'),rail=element('aside')
  dialog.className='save-console'
  dialog.lang=language
  dialog.setAttribute('aria-label',heading)
  screen.className='console-screen'
  rail.className='console-rail'
  const background=document.querySelector('#settings .contours').cloneNode(true)
  background.querySelector('filter').id=kind+'-terrain'
  background.querySelector('rect').setAttribute('filter','url(#'+kind+'-terrain)')
  const instrument=document.querySelector('#settings .instrument').cloneNode(true)
  const title=instrument.querySelector('h2')
  title.removeAttribute('id')
  title.textContent=heading
  screen.append(background)
  rail.append(instrument)
  dialog.append(screen,rail)
  return {dialog,screen,rail}
}
