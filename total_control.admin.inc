<?php
// $Id$

/**
 * @file
 * This module enables a page to be used as an administrative dashboard
 * Also included are several views for site administration
 *
 */

/**
 * menu callback for settings page
 */
function total_control_admin_settings(){
  // Redirect on log in
  $form['total_control_login_redirect'] = array(
    '#type' => 'checkbox',
    '#title' => t('Redirect administrators to Dashboard after log in'),
    '#default_value' => variable_get('total_control_login_redirect', 0),
    '#description' => t('Users with the !permission can be automatically redirected to the Dashboard when they log in.', array('!permission' => l(t('Have Total Control permission'), 'admin/user/permissions'))),
    );
  
  // Panel pane settings
  $form['total_control_configure_links'] = array(
    '#type' => 'checkbox',
    '#title' => t('Show configure links on "Create Content" panel'),
    '#default_value' => variable_get('total_control_configure_links', 1),
    '#description' => t('Configure links go to the edit content type pages'),
    );
  
  $overridden = '<strong>' . t('  Automatic settings override these options.') . '</strong>';
  $collapse_type = FALSE;
  $collapse_role = FALSE;
  $collapse_auto = TRUE;
  $disable_type_pane = '';
  $disable_type_page = '';
  $disable_role_pane = '';
  $disable_role_page = '';
  $auto_pane_default = variable_get('total_control_auto_panels', array());
  $auto_page_default = variable_get('total_control_auto_pages', array());
  
  $types = node_get_types();
  $options = array();
  foreach ($types as $machine => $type){
    $options[$machine] = $type->name;
  }
  if (!empty($auto_pane_default) && !($auto_pane_default['type'] === 0)){
    $disable_type_pane = TRUE;
    $collapse_auto = FALSE;
  }
  if (!empty($auto_page_default) && !($auto_page_default['type'] === 0)){
    $disable_type_page = TRUE;
    $collapse_auto = FALSE;
  }
  if ((!empty($auto_page_default) && !empty($auto_pane_default)) 
  && !($auto_page_default['type'] === 0) && !($auto_pane_default['type'] === 0)) {
    $collapse_type = TRUE;
  }
  
  $roles = user_roles(TRUE);
  $role_options = array();
  $role_defaults = array(2);
  foreach ($roles as $rid => $role){
    // Don't provide an option that is not changeable.
    if ($rid != 2){
     $role_options[$rid] = $role; 
    }
  }
  if (!empty($auto_pane_default) && !($auto_pane_default['role'] === 0)){
    $disable_role_pane = TURE;
    $collapse_auto = FALSE;
  }
  if (!empty($auto_page_default) && !($auto_page_default['role'] === 0)){
    $disable_role_page = TURE;
    $collapse_auto = FALSE;
  }
  if (count($roles) == 1 || ((!($auto_page_default['role'] === 0) && !($auto_pane_default['role'] === 0)) && (!empty($auto_page_default) && !empty($auto_pane_default)) )) {
    $collapse_role = TRUE;
  }
  
  $auto_options = array(
    'type' => t('Content Types'), 
    // TODO 'role' => t('User Roles'),
  );

  // Content types, pages and panes
  $form['types'] = array(
    '#type' => 'fieldset',
    '#title' => t('Types of content: pages and panes'),
    '#collapsible' => TRUE,
    '#collapsed' => $collapse_type,
    );
  $text = t('Make panes on the dashboard for these content types.');
  $description = ($disable_type_pane) ? $text . $overridden : $text;
  $form['types']['total_control_type_panels'] = array(
    '#type' => 'checkboxes',
    '#title' => t('On the Dashboard'),
    '#options' => $options,
    '#description' => $description,
    '#default_value' => variable_get('total_control_type_panels', array()),
    '#disabled' => $disable_type_pane,
    );
  $text = t('Make administration pages for these content types.');
  $description = ($disable_type_page) ? $text . $overridden : $text;
  $form['types']['total_control_type_pages'] = array(
    '#type' => 'checkboxes',
    '#title' => t('Administration Pages'),
    '#options' => $options,
    '#description' => $description,
    '#default_value' => variable_get('total_control_type_pages', array()),
    '#disabled' => $disable_type_page,
    );
  
  // User roles, pages and panes.
  $form['users'] = array(
    '#type' => 'fieldset',
    '#title' => t('Types of users: pages and panes'),
    '#collapsible' => TRUE,
    '#collapsed' => $collapse_role,
    );
  if (!empty($role_options)) {
    $form['users']['total_control_role_panels'] = array(
      '#type' => 'checkboxes',
      '#title' => t('On the Dashboard'),
      '#options' => $role_options,
      '#description' => t('Make panes on the dashboard for these user roles.  A pane is always provided for the Authenticated user role.'),
      '#default_value' => variable_get('total_control_role_panels', $role_defaults),
      );
    $form['users']['total_control_role_pages'] = array(
      '#type' => 'checkboxes',
      '#title' => t('Administration Pages'),
      '#options' => $role_options,
      '#description' => t('Make administration pages for these user roles.  A page is always provided for the Authenticated user role.'),
      '#default_value' => variable_get('total_control_role_pages', $role_defaults),
      );
  }
  else {
    $form['users']['total_control_role_info'] = array(
      '#type' => 'markup',
      '#title' => t('User role options'),
      '#value' => '<p>' . t('As you add user roles to your site, more options will be made available to you here.') . '</p>',
      );
    }
    
  // Automatically add displays.
  $form['auto'] = array(
    '#type' => 'fieldset',
    '#title' => t('Advanced Settings: Automatically add pages and panes'),
    '#collapsible' => TRUE,
    '#collapsed' => $collapse_auto,
    );
  $form['auto']['total_control_auto_panels'] = array(
    '#type' => 'checkboxes',
    '#title' => t('On the Dashboard'),
    '#options' => $auto_options,
    '#description' => t('Automatically make panes on the dashboard when new content types or roles added.'),
    '#default_value' => $auto_pane_default,
    );
  $form['auto']['total_control_auto_pages'] = array(
    '#type' => 'checkboxes',
    '#title' => t('Administration Pages'),
    '#options' => $auto_options,
    '#description' => t('Automatically make administration pages when new content types or roles are added.'),
    '#default_value' => $auto_page_default,
    );
  
  $form['#submit'][] = 'total_control_admin_settings_submit';
  return system_settings_form($form);
}

/**
 * Submit function for settings page
 * Adds view displays based on settings.
 */
function total_control_admin_settings_submit($form, &$form_state){
  
  $panes = variable_get('total_control_type_panels', array());
  $pages = variable_get('total_control_type_pages', array());
  $paneview = views_get_view('control_content_panes');
  $pageview = views_get_view('control_content');
  $types = node_get_types();
  
  foreach ($types as $machine => $type){  
    // Check to see if something has changed for pane settings.
    if (!($form_state['values']['total_control_type_panels'][$machine] === $panes[$machine])) {
      if ($form_state['values']['total_control_type_panels'][$machine] === $machine){
        // Add a new view display, but prevent overwriting existing views.
        if (!$paneview->display['pane_tc_'.$machine]) {
          drupal_set_message('adding pane view: ' . $machine);
          total_control_add_views_pane_display($paneview, $machine, $type->name);
        }
        else {
          drupal_set_message(t('Total Control was unable to create your !type pane view because a view already exists with the name: !name', array('!type' => $type->name, '!name' => 'pane_tc_'.$machine)));
        }
      }
      else {
        // Delete the view display.
        drupal_set_message('deleting pane view: ' . $machine);
        total_control_views_delete_pane_display($machine);
      }
    }
    
    // Check to see if something has changed for page settings.
    if (!($form_state['values']['total_control_type_pages'][$machine] === $pages[$machine])) {
      if ($form_state['values']['total_control_type_pages'][$machine] === $machine){
        // Add a new view display, but prevent overwriting existing views.
        if (!$pageview->display['page_tc_'.$machine]) {
          drupal_set_message('adding page view: ' . $machine);
          total_control_add_views_page_display($pageview, $machine, $type->name);
        }
        else {
          drupal_set_message(t('Total Control was unable to create your !type page view because a view already exists with the name: !name', array('!type' => $type->name, '!name' => 'pane_tc_'.$machine)));
        }
      }
      else {
        drupal_set_message('deleting page view: ' . $machine);
        total_control_views_delete_page_display($pageview, $type->name, $machine); 
      }
    }
  }
}
