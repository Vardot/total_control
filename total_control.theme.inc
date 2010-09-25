<?php
// $Id$

/**
 * @file
 * Theme functions.
 *
 */

/*
 * Theme function for site overview.
 */
function theme_total_control_overview($overview){
  $content =  '<div class="total-control-site-overview">';
  $content .= '  <strong>'.t('Content').'</strong>';
  $content .=    theme('item_list', $overview['content']);
  $content .= '  <strong>'.t('Users').'</strong>';
  $content .=    theme('item_list', $overview['users']);
  $content .= '</div>';
  
  return $content;
}

/*
 * Theme function for content overview.
 */
function theme_total_control_overview_content($overview){
  $content =  '<div class="total-control-content-overview">';
  $content .= theme('item_list', $overview);
  $content .= '</div>';
  
  return $content;
}

/*
 * Theme function for user overview.
 */
function theme_total_control_overview_users($overview){
  $content =  '<div class="total-control-user-overview">';
  $content .= theme('item_list', $overview);
  $content .= '</div>';
  
  return $content;
}

/*
 * Theme function for create content pane.
 */
function theme_total_control_create($create){
  $content =  '<div class="total-control-content-overview">';
  $content .=     theme('item_list', $create);
  $content .= '</div>';
  
  return $content;
}